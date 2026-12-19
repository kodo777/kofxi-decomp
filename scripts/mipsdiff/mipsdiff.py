#!/usr/bin/env python3
"""mipsdiff: verify a non-matching attempt against the original by running both in one R5900 interpreter (scripts/mipsdiff/ee.py).
Decision of 2026-12-19 (docs/PORT.md 'Verifying attempts'): an attempt may run in the port once it passes here; functions that touch
hardware registers, COP0 or syscalls stay on fnstat.

  mipsdiff.py validate [--captures] [--matched N] [--seed S]
      the interpreter's own checks: every real PCSX2 capture in build/fnstat (the interpreter's run of the original from before.bin
      must write what PCSX2 wrote and return what it returned), and N matched units linked from their CodeWarrior objects
      (identical code: every run must agree trivially, which exercises the linker and the harness)
  mipsdiff.py check UNIT [--runs N] [--base IMAGE] [--seed S] [--record] [-v] [--src FILE (another source, e.g. a planted bug)]
      the attempt nonmatching/UNIT.c compiled with CodeWarrior and linked at 0x02000000, against the original at its address, on the
      base image (a PCSX2 RAM snapshot: RAM 0x100000-0x2000000 then the scratchpad, fnstat's layout; default
      build/mipsdiff/base.bin) with randomised arguments and randomised bytes among those the original reads; runs are kept when
      they reach a new branch direction of the original (coverage-guided). Verified: every run equal and every reachable branch
      direction of the original covered; --record then appends the unit to config/port_verified.tsv (method, runs, coverage).
  mipsdiff.py snapshot OUT [--slot N | --socket PATH]
      reads EE RAM and the scratchpad from a paused PCSX2 over PINE (twice; refuses if the reads differ, i.e. the game was not
      paused) into OUT; the PINE connection is fnstat's (--slot/--socket as for fnstat.py capture)
Exit: 0 verified / validation passed, 1 a difference or uncovered branches, 2 usage, 3 not verifiable here (hardware, unsupported).
"""
import json, os, random, re, struct, subprocess, sys, hashlib, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ee
from ee import EE, M64, M32, RAM_SIZE, EXT_BASE, EXT_SIZE, SPR_BASE, SPR_SIZE

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ELF = os.path.join(R, 'orig/SLPS_256.60')
CODE_LO, CODE_HI = 0x100000, 0x358400          # game and library code (config/splat.yaml: data starts at 0x358400)
RODATA = (0x3D4700, 0x405700)                  # .rodata (splat.yaml file 0x2D4800-0x305800): constant, never an input
OUT = os.path.join(R, 'build/mipsdiff')
STACK_SP = 0x01FF0000
STACK_WINDOW = 0x10000                         # bytes below the entry sp: locals, never compared (the two frames differ)

def die(msg, rc=2): print(msg, file=sys.stderr); sys.exit(rc)

# ---- images ---------------------------------------------------------------------------------------------------------------
def elf_bytes():
    e = open(ELF, 'rb').read()
    phoff, phnum = struct.unpack_from('<I', e, 28)[0], struct.unpack_from('<H', e, 44)[0]
    return e, [struct.unpack_from('<8I', e, phoff + 32 * i) for i in range(phnum)]

def base_image(path=None):
    """RAM (RAM_SIZE) and scratchpad from a snapshot, or from the ELF (data as loaded, BSS zero); code always from the ELF"""
    ram = bytearray(RAM_SIZE); spr = bytearray(SPR_SIZE)
    e, ph = elf_bytes()
    if path:
        b = open(path, 'rb').read()
        if len(b) != 0x1F00000 + SPR_SIZE: die('%s: not a RAM snapshot (%d bytes)' % (path, len(b)))
        ram[0x100000:] = b[:0x1F00000]; spr[:] = b[0x1F00000:]
    else:
        for t, off, va, pa, fs, ms, fl, al in ph:
            if t == 1 and fs and va < RAM_SIZE: ram[va:va + fs] = e[off:off + fs]
    for t, off, va, pa, fs, ms, fl, al in ph:   # code from the ELF (a capture's hooked entry words, nothing else differs)
        if t == 1 and va == 0x100000: ram[CODE_LO:CODE_HI] = e[off:off + CODE_HI - CODE_LO]
    return ram, spr

# ---- symbols --------------------------------------------------------------------------------------------------------------
_syms = None
def symbols():
    global _syms
    if _syms is None:
        _syms = {}
        for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
            m = re.match(r'\s*([A-Za-z_.$][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', l)
            if m: _syms[m.group(1)] = int(m.group(2), 16)
    return _syms

def sym_addr(n):
    s = symbols()
    if n in s: return s[n]
    m = re.fullmatch(r'(?:FUN|D|g|s|func|jtbl|lbl)_([0-9A-Fa-f]{6,8})', n)
    return int(m.group(1), 16) if m else None

_labels = None
def func_end(a):
    global _labels
    if _labels is None: _labels = sorted(int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json'))))
    import bisect
    i = bisect.bisect_right(_labels, a)
    return _labels[i] if i < len(_labels) else a + 4

# ---- CodeWarrior objects --------------------------------------------------------------------------------------------------
def compile_cw(src, out):
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if 'build/asm_inc' in open(src).read():
        subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/inc_asm.py'), '--src', os.path.relpath(src, R)], cwd=R, capture_output=True)
    r = subprocess.run([os.path.join(R, 'scripts/gap.sh'), 'mwcps2-3.0.1b198-051011', os.path.abspath(src), out, '-O4,p',
                        '-i', os.path.join(R, 'src'), '-i', os.path.join(R, 'include')], cwd=R, capture_output=True, text=True)
    if r.returncode or not os.path.exists(out): die('%s does not compile with CodeWarrior:\n%s' % (src, (r.stdout + r.stderr)[-1500:]), 3)

def find_in_image(image, data, mask, lo=CODE_HI, hi=0x01E00000):
    """the one address in image[lo:hi] where `data` sits, bytes under `mask` (relocated words) ignored; None if none or several"""
    runs = []; k = 0
    while k < len(data):
        if mask[k]: k += 1; continue
        j = k
        while j < len(data) and not mask[j]: j += 1
        runs.append((j - k, k)); k = j
    if not runs or max(runs)[0] < 8: return None
    n, off = max(runs); key = bytes(data[off:off + n]); found = []
    p = image.find(key, lo + off, hi)
    while p >= 0 and len(found) < 2:
        a = p - off
        if all(mask[x] or image[a + x] == data[x] for x in range(len(data))): found.append(a)
        p = image.find(key, p + 1, hi)
    return found[0] if len(found) == 1 else None

def link(obj, ext, base=EXT_BASE, image=None):
    """lays the object's allocated sections out from `base` in the ext region and applies its REL relocations. Data symbols that
    have a PS2 address (by name) are bound there, so a static the original keeps at a fixed address is the same memory. An
    anonymous data section (rodata, statics) found in `image` at one address is bound there when it has no relocations (the same
    memory for both sides); with relocations (a jump table into the attempt's code) it stays a private copy and its original
    range is reported as shadowed (never mutated: the two sides would see different values).
    Returns (functions {name: address}, info {'bound': [(name, addr, size)], 'shadow': [(lo, hi)], 'private': [(name, writable, size)]})"""
    b = open(obj, 'rb').read()
    shoff, shentsize, shnum, shstrndx = struct.unpack_from('<I', b, 32)[0], *struct.unpack_from('<HHH', b, 46)
    secs = [struct.unpack_from('<10I', b, shoff + i * shentsize) for i in range(shnum)]
    def name(off, tab): s = secs[tab]; o = s[4] + off; return b[o:b.index(b'\0', o)].decode()
    sname = [name(s[0], shstrndx) for s in secs]
    relocated = {}
    for i, s in enumerate(secs):
        if s[1] == 9:
            m = relocated.setdefault(s[7], set())
            for k in range(s[5] // 8): m.update(range(struct.unpack_from('<I', b, s[4] + 8 * k)[0], struct.unpack_from('<I', b, s[4] + 8 * k)[0] + 4))
    addr = {}; cur = base; linfo = {'bound': [], 'shadow': [], 'private': []}
    for i, s in enumerate(secs):
        typ, flags, size, align = s[1], s[2], s[5], max(s[8], 1)
        if not (flags & 2) or sname[i].startswith('.mwcats'): continue    # SHF_ALLOC
        data = b[s[4]:s[4] + size] if typ != 8 else bytes(size)          # SHT_NOBITS
        if not (flags & 4) and typ != 8 and size and image is not None:  # a data section: is it in the original image?
            rel = relocated.get(i, set())
            orig = find_in_image(image, data, [x in rel for x in range(size)])
            if orig is not None and not rel:
                addr[i] = orig; linfo['bound'].append((sname[i], orig, size)); continue
            if orig is not None: linfo['shadow'].append((orig, orig + size))
            else: linfo['private'].append((sname[i], bool(flags & 1), size))
        elif not (flags & 4) and size: linfo['private'].append((sname[i], bool(flags & 1), size))
        cur = (cur + max(align, 16) - 1) & ~(max(align, 16) - 1)
        addr[i] = cur
        o = cur - EXT_BASE
        if o + size > EXT_SIZE: die('the attempt does not fit the link region', 3)
        ext[o:o + size] = data
        cur += size
    symtab = next(i for i, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]; strtab = st[6]
    syms = []
    for k in range(st[5] // 16):
        nm, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', b, st[4] + 16 * k)
        syms.append((name(nm, strtab) if nm else '', val, size, info, shndx))
    funcs = {}; symval = []
    for n, val, size, info, shndx in syms:
        typ, bind = info & 15, info >> 4
        if shndx == 0:
            a = sym_addr(n) if n else 0
            symval.append(a)                    # None: unresolved (an error if a relocation uses it)
        elif shndx in addr:
            v = addr[shndx] + val
            if typ == 1 and n:                  # STT_OBJECT with a PS2 address: the real memory
                pa = sym_addr(n)
                if pa is not None: v = pa
            symval.append(v)
            if typ == 2 and n: funcs[n] = v
        else: symval.append(0)
    def put(o, v): ext[o - EXT_BASE:o - EXT_BASE + 4] = (v & M32).to_bytes(4, 'little')
    def get(o): return int.from_bytes(ext[o - EXT_BASE:o - EXT_BASE + 4], 'little')
    for i, s in enumerate(secs):
        if s[1] != 9 or s[7] not in addr: continue   # SHT_REL for an allocated section
        tgt = addr[s[7]]; pending = {}
        for k in range(s[5] // 8):
            off, info = struct.unpack_from('<II', b, s[4] + 8 * k)
            si, typ = info >> 8, info & 255
            S = symval[si]
            if S is None: die('unresolved symbol %s in %s' % (syms[si][0], obj), 3)
            P = tgt + off; w = get(P)
            if typ == 2: put(P, w + S)
            elif typ == 4: put(P, (w & 0xFC000000) | ((((w & 0x3FFFFFF) << 2) + S) >> 2 & 0x3FFFFFF))
            elif typ == 5: pending.setdefault(si, []).append(P)
            elif typ == 6:
                lo = ee.sx16(w & 0xFFFF)
                for hp in pending.pop(si, []):
                    hw = get(hp); ahl = ((hw & 0xFFFF) << 16) + lo + S
                    put(hp, (hw & 0xFFFF0000) | (((ahl + 0x8000) >> 16) & 0xFFFF))
                put(P, (w & 0xFFFF0000) | ((S + lo) & 0xFFFF))
            else: die('relocation type %d in %s' % (typ, obj), 3)
        if any(pending.values()): die('HI16 without LO16 in %s' % obj, 3)
    return funcs, linfo

# ---- C signatures (types of parameters and result, from the attempt's definition) ------------------------------------------
def signature(csrc, fname):
    s = re.sub(r'/\*.*?\*/', ' ', open(csrc).read(), flags=re.S)
    m = re.search(r'(^|\n)\s*([A-Za-z_][\w\s\*]*?)\b' + re.escape(fname) + r'\s*\(([^)]*)\)\s*\{', s)
    if not m: return None
    ret = m.group(2).split(); params = []
    for p in m.group(3).split(','):
        p = p.strip()
        if not p or p == 'void': continue
        params.append('f' if re.match(r'(const\s+)?(float|double)\b', p) and '*' not in p else 'p' if '*' in p else 'i')
    rt = 'void' if ret[-1:] == ['void'] and '*' not in m.group(2) else 'f' if ret and ret[-1] in ('float', 'double') else 'i'
    return rt, params

# ---- call-site argument values --------------------------------------------------------------------------------------------
def callsite_args(ram, target, nargs):
    """values the original code passes in a0..t3 to `target` when they are constants or loaded from a fixed address (read from the
    base image): lui/addiu/ori/lw/lh/lhu/lb/lbu patterns in the 16 instructions before each jal (and its delay slot)"""
    regs = [4, 5, 6, 7, 8, 9, 10, 11][:nargs]
    out = [set() for _ in regs]
    jal = 0x0C000000 | (target >> 2)
    data = memoryview(ram)
    for pc in range(CODE_LO, CODE_HI, 4):
        if int.from_bytes(data[pc:pc + 4], 'little') != jal: continue
        hi = {}; val = {}
        for q in range(max(CODE_LO, pc - 64), pc + 8, 4):
            if q == pc: continue
            w = int.from_bytes(data[q:q + 4], 'little'); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
            if op == 15: hi[rt] = imm << 16; val.pop(rt, None)
            elif op == 9 and rs == 0: val[rt] = ee.sx16(imm) & M32
            elif op == 9 and rs in hi: val[rt] = (hi[rs] + ee.sx16(imm)) & M32
            elif op == 13 and rs == 0: val[rt] = imm
            elif op in (35, 33, 37, 32, 36) and rs in hi:
                a = (hi[rs] + ee.sx16(imm)) & M32; n = {35: 4, 33: 2, 37: 2, 32: 1, 36: 1}[op]
                if 0x100000 <= a < RAM_SIZE - 4 and not a & (n - 1):
                    v = int.from_bytes(ram[a:a + n], 'little')
                    if op == 33 and v & 0x8000: v -= 0x10000
                    if op == 32 and v & 0x80: v -= 0x100
                    val[rt] = v & M32
            elif op == 0 and (w & 63) in (0x25, 0x2D) and rt == 0: val.pop((w >> 11) & 31, None)   # move from an unknown
            elif rt in val and op not in (43, 40, 41, 63, 57, 31): val.pop(rt, None)
        for i, r in enumerate(regs):
            if r in val: out[i].add(val[r])
    return [sorted(s) for s in out]

INTERESTING = [0, 1, 2, 3, 4, 7, 8, 15, 16, 31, 32, 63, 64, 100, 127, 128, 255, 256, 0x7FFF, 0x8000, 0xFFFF, 0x10000, -1, -2, -128, -32768,
               0x7FFFFFFF, -0x80000000]
FLOATS = [0.0, -0.0, 1.0, -1.0, 0.5, 2.0, 10.0, 90.0, 180.0, 270.0, 320.0, 360.0, 1e-3, 1e6, -1e6, 3.4e38]
def fbits(x): return struct.unpack('<I', struct.pack('<f', x))[0]

# ---- library functions modelled instead of run (each one listed in the report and in config/port_verified.tsv) ----------------
def _nop(m): pass
MODELS = {
    0x10D4B0: ('SyncDCache', _nop),     # data-cache writeback of a range (cache ops, TagLo): no data effect without a cache
}
def _sema(m):
    m.gpr[2] = m.sema_next; m.sema_next += 1

def _ret_a0(m): m.gpr[2] = m.gpr[4]
def _poll(m):
    m.gpr[2] = m.gpr[4] if not (m.poll_fail >> (m.poll_n & 31)) & 1 else -1; m.poll_n += 1

def _ret(v):
    def f(m): m.gpr[2] = v
    return f
SYSCALLS = {                            # kernel calls with no clock or hardware input, the same answer for both sides
    62: ('EndOfHeap', _ret(0x01F00000)),    # the heap end the kernel reports (a fixed value: both sides call it alike)
    100: ('FlushCache', _ret(0)),
    124: ('Deci2Call', _ret(-1)),           # debugger channel: absent on a retail console
    64: ('CreateSema', _sema),              # ids from a per-run counter, the same sequence on both sides
    65: ('DeleteSema', _ret_a0),
    66: ('SignalSema', _ret_a0),
    68: ('WaitSema', _ret_a0),              # single-threaded: the wait returns at once
    69: ('PollSema', _poll),                # success or failure is part of the input (both get covered)
}

# ---- one call ---------------------------------------------------------------------------------------------------------------
class Result:
    def __init__(self, status, detail='', mem=None, regs=None, steps=0, models=()):
        self.status, self.detail, self.mem, self.regs, self.steps, self.models = status, detail, mem, regs, steps, set(models)

class Machine:
    """one base image shared by every run: a run journals its writes (and the input mutation's) and undoes them afterwards"""
    def __init__(self, ram, spr, ext):
        self.ram, self.spr, self.ext = ram, spr, ext
        self.m = EE(ram, spr, ext); self.m.models = MODELS; self.m.syscalls = SYSCALLS

    def run(self, pc, args, fargs, mem=None, cover=None, fn_range=None, fn_reads=None, reads=None, max_steps=2_000_000):
        m = self.m
        for regs in (m.gpr, m.gprh, m.fpr): regs[:] = [0] * 32      # in place: decoded instructions hold these lists
        m.lo = m.hi = m.lo1 = m.hi1 = m.acc = m.fcc = m.sa = 0
        m.status = 0x70030C13; m.sema_next = 1; m.poll_n = 0; m.poll_fail = (mem or {}).get('poll', 0); m.steps = 0; m.max_steps = max_steps; m.models_used = set()
        m.cover = cover; m.fn_range = fn_range; m.fn_reads = fn_reads; m.reads = reads
        m.undo = []
        for a, v in (mem or {}).items():
            if a != 'poll': m.wr(a, 1, v)          # the input's byte changes, journaled like any write
        nin = len(m.undo)
        status, detail = 'ok', ''
        try:
            m.call(pc, args, fargs, sp=STACK_SP)
        except ee.Hardware as e: status, detail = 'hardware', str(e)
        except ee.Unsupported as e: status, detail = 'unsupported', str(e)
        except ee.Fault as e: status, detail = 'fault', re.sub(r' at 0x[0-9A-F]+$', '', str(e)) if 'unaligned' in str(e) else str(e)
        except ee.Timeout as e: status, detail = 'timeout', str(e)
        written = {}
        lo = STACK_SP - STACK_WINDOW
        for buf, o, old, a in m.undo[nin:]:
            for k in range(len(old)):
                if not (lo <= a + k < STACK_SP): written[a + k] = None
        for a in written:                                      # final values, before undoing
            bm, bo = m._where(a, 1); written[a] = bm[bo]
        for buf, o, old, a in reversed(m.undo): buf[o:o + len(old)] = old
        m.undo = None
        regs = None
        if status == 'ok':
            regs = {'v0': m.gpr[2], 'v1': m.gpr[3], 'f0': m.fpr[0]}
            regs.update({'s%d' % i: (m.gpr[16 + i], m.gprh[16 + i]) for i in range(8)}); regs['fp'] = (m.gpr[30], m.gprh[30]); regs['sp'] = m.gpr[29]
            regs.update({'f%d' % i: m.fpr[i] for i in range(20, 32)})
        return Result(status, detail, written, regs, m.steps, m.models_used)

    def byte(self, a, mem):
        if a in (mem or {}): return mem[a]
        bm, bo = self.m._where(a, 1); return bm[bo]

def differences(mach, a, b, rtype, mem):
    """a, b: Results of the original and the attempt on the same input. What differs (empty: equal)."""
    if a.status != b.status: return ['outcome: original %s %s / attempt %s %s' % (a.status, a.detail, b.status, b.detail)]
    if a.status in ('hardware', 'unsupported', 'timeout'): return []
    out = []
    d = []
    for addr in sorted(set(a.mem) | set(b.mem)):
        x = a.mem.get(addr); y = b.mem.get(addr)
        if x is None: x = mach.byte(addr, mem)
        if y is None: y = mach.byte(addr, mem)
        if x != y: d.append((addr, x, y))
    if d: out.append('memory: %d bytes differ, first at 0x%X (original %02X, attempt %02X)' % (len(d), *d[0]))
    if a.status == 'ok':
        if rtype == 'i' and a.regs['v0'] & M32 != b.regs['v0'] & M32: out.append('v0: 0x%X / 0x%X' % (a.regs['v0'], b.regs['v0']))
        if rtype == 'f' and a.regs['f0'] != b.regs['f0']: out.append('f0: 0x%08X / 0x%08X' % (a.regs['f0'], b.regs['f0']))
        for k in ['s%d' % i for i in range(8)] + ['fp', 'sp'] + ['f%d' % i for i in range(20, 32)]:
            if a.regs[k] != b.regs[k]: out.append('callee-saved %s not preserved alike' % k)
    return out

def run_one(code_pc, ram0, spr0, ext0, args, fargs, max_steps=2_000_000):
    """a single run on private copies (validate's matched-unit pass)"""
    return Machine(bytearray(ram0), bytearray(spr0), bytearray(ext0)).run(code_pc, args, fargs, max_steps=max_steps)

# ---- coverage ---------------------------------------------------------------------------------------------------------------
def branches(ram, lo, hi):
    """conditional branches of the original in [lo, hi): {pc: likely?}"""
    out = {}
    for pc in range(lo, hi, 4):
        w = int.from_bytes(ram[pc:pc + 4], 'little'); op = w >> 26; rt = (w >> 16) & 31; rs = (w >> 21) & 31
        if op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19)) or (op == 17 and rs == 8):
            if op == 4 and rs == 0 and rt == 0: continue            # b (beq zero, zero): unconditional
            out[pc] = op >= 20 or (op == 1 and rt in (2, 3, 18, 19)) or (op == 17 and rt & 2)
    return out

def constants(ram, lo, hi):
    """immediates of the original (comparison and mask constants, small loads): the mutation dictionary"""
    out = set()
    for pc in range(lo, hi, 4):
        w = int.from_bytes(ram[pc:pc + 4], 'little'); op = w >> 26; imm = w & 0xFFFF
        if op in (8, 9, 10, 11, 24, 25): v = ee.sx16(imm)
        elif op in (12, 13, 14): v = imm
        else: continue
        if -0x10000 < v < 0x10000:
            for d in (-1, 0, 1): out.add((v + d) & M32)
    return sorted(out)

# ---- check -----------------------------------------------------------------------------------------------------------------
def check(unit, runs, base, seed, record, verbose, src=None):
    src = src or os.path.join(R, 'nonmatching', unit + '.c')
    if not os.path.exists(src): die('no attempt %s' % src)
    obj = os.path.join(OUT, 'obj', unit + '.o'); compile_cw(src, obj)
    ram0, spr0 = base_image(base)
    ext0 = bytearray(EXT_SIZE)
    funcs, info = link(obj, ext0, image=ram0)
    mach = Machine(ram0, spr0, ext0)
    for n, a, z in info['bound']: print('  %s: bound to the original at 0x%X (%d bytes)' % (n, a, z))
    for lo_, hi_ in info['shadow']: print('  a relocated table of the original at 0x%X-0x%X: private copy, never mutated' % (lo_, hi_))
    for n, w, z in info['private']:
        print('  %s (%d bytes, %s): not found in the original image: a private copy%s' % (n, z, 'writable' if w else 'read-only',
              ' (statics the original keeps elsewhere: differences there are real or need a name)' if w else ''))
    shadow = info['shadow'] + [RODATA]
    rnd = random.Random(seed)
    total_ok = True; summary = []
    for fname, apc in sorted(funcs.items()):
        opc = sym_addr(fname)
        if opc is None or not (CODE_LO <= opc < CODE_HI): continue
        rtype, params = signature(src, fname) or ('i', ['i'] * 4)
        lo, hi = opc, func_end(opc)
        brs = branches(ram0, lo, hi); dic = constants(ram0, lo, hi)
        cand = callsite_args(ram0, opc, len(params))
        print('%s (0x%X, %d bytes; attempt at 0x%X): %d conditional branches, %d parameters %s, returns %s; %d call sites seen'
              % (fname, opc, hi - lo, apc, len(brs), len(params), ''.join(params) or '-', rtype, max([len(c) for c in cand] or [0])))
        cover = {}; corpus = []; diffs = []; outcomes = {}; used = set()
        fn_reads = set()                                   # bytes the function's own instructions read (all runs)
        all_reads = set()                                  # bytes read anywhere in the call, callees included
        ints = [i for i, p in enumerate(params) if p != 'f']; flts = [i for i, p in enumerate(params) if p == 'f']
        def val(p, i):
            c = cand[i] if i < len(cand) else []
            if p == 'f': return fbits(rnd.choice(FLOATS)) if rnd.random() < .6 else fbits(rnd.uniform(-1000, 1000))
            r = rnd.random()
            if c and r < .6: return rnd.choice(c)
            if r < .8: return rnd.choice(dic or INTERESTING) & M32
            return rnd.choice(INTERESTING) & M32 if p == 'i' else 0
        def fresh(): return {'args': [val(p, i) for i, p in enumerate(params)], 'mem': {} if rnd.random() < .7 else {'poll': rnd.getrandbits(32)}}
        def mutate(inp):
            n = {'args': list(inp['args']), 'mem': dict(inp['mem'])}
            fr = sorted(x for x in fn_reads if not (CODE_LO <= x < CODE_HI) and not (STACK_SP - STACK_WINDOW <= x < STACK_SP + 0x400) and not any(l <= x < h for l, h in shadow)); ar = sorted(x for x in all_reads if not any(l <= x < h for l, h in shadow))
            if rnd.random() < .05: n['mem']['poll'] = rnd.getrandbits(32)
            for _ in range(rnd.choice((1, 1, 2, 3))):
                if params and (not (fr or ar) or rnd.random() < .3):
                    i = rnd.randrange(len(params)); n['args'][i] = val(params[i], i)
                elif fr or ar:
                    a = rnd.choice(fr if fr and (not ar or rnd.random() < .6) else ar); r = rnd.random()
                    if r < .45: v = rnd.choice(dic or INTERESTING); width = rnd.choice((1, 2, 4))
                    elif r < .65: v = rnd.randrange(256); width = 1
                    elif r < .85: v = mach.byte(a, n['mem']) ^ (1 << rnd.randrange(8)); width = 1
                    else: v = rnd.choice(INTERESTING); width = 4
                    a0 = a & ~(width - 1)
                    for k in range(width): n['mem'][a0 + k] = (v >> (8 * k)) & 255
            return n
        t0 = time.time()
        for k in range(runs):
            inp = fresh() if not corpus or rnd.random() < .1 else mutate(rnd.choice(corpus))
            iargs = [inp['args'][i] for i in ints][:8]; fargs = [inp['args'][i] for i in flts][:8]
            cov = {}; rd = set() if k < 50 or k % 25 == 0 else None
            try:
                a = mach.run(opc, iargs, fargs, inp['mem'], cover=(lo, hi, cov), fn_range=(lo, hi), fn_reads=fn_reads, reads=rd)
                b = mach.run(apc, iargs, fargs, inp['mem'])
            except ee.Fault:                                # the input's own byte changes hit a bad address: not an input
                continue
            stop = [(r, who) for r, who in ((a, 'original'), (b, 'attempt')) if r.status in ('hardware', 'unsupported')]
            if stop and any(isinstance(x, int) for x in inp['mem']):
                outcomes['wild'] = outcomes.get('wild', 0) + 1  # reached only through mutated memory (a wild pointer): not an input
                continue
            for r, who in stop:
                print('  not verifiable here (%s): %s (%s)' % (who, r.status, r.detail)); return 3
            outcomes[a.status] = outcomes.get(a.status, 0) + 1
            if a.status in ('fault', 'timeout'):            # the original crashes or loops on this input (a wild pointer or a cycle
                continue                                    # from the mutation, a null): not an input the game gives it; not compared
            if rd: all_reads |= {x for x in rd if not (CODE_LO <= x < CODE_HI) and not (STACK_SP - STACK_WINDOW <= x < STACK_SP + 0x400)}
            used |= a.models | b.models
            d = differences(mach, a, b, rtype, inp['mem'])
            if d:
                diffs.append((inp, d))
                if len(diffs) <= 50:
                    os.makedirs(os.path.join(OUT, 'diffs'), exist_ok=True)
                    with open(os.path.join(OUT, 'diffs', '%s.jsonl' % fname), 'a' if len(diffs) > 1 else 'w') as f:
                        f.write(json.dumps({'run': k, 'args': inp['args'], 'mem': {str(x): v for x, v in inp['mem'].items()}, 'diff': d}) + '\n')
                if len(diffs) <= 5: print('  DIFFERENCE on run %d (args %s, %d bytes changed): %s' % (k, ' '.join('%X' % x for x in inp['args']), len(inp['mem']), '; '.join(d)))
            new = False
            for pc, c in cov.items():
                e = cover.setdefault(pc, [0, 0])
                for t in (0, 1):
                    if c[t] and not e[t]: new = True
                    e[t] += c[t]
            if new and a.status == 'ok': corpus.append(inp)
            if verbose and k % 500 == 0: print('  run %d: %d/%d directions, corpus %d, %d bytes read, %.0fs' % (k, sum((cover.get(pc, [0, 0])[0] > 0) + (cover.get(pc, [0, 0])[1] > 0) for pc in brs), 2 * len(brs), len(corpus), len(fn_reads), time.time() - t0))
        covered = sum((cover.get(pc, [0, 0])[0] > 0) + (cover.get(pc, [0, 0])[1] > 0) for pc in brs)
        need = 2 * len(brs)
        pct = 100.0 * covered / need if need else 100.0
        missing = ['0x%X %s' % (pc, ('not taken', 'taken')[t]) for pc in sorted(brs) for t in (0, 1) if not cover.get(pc, [0, 0])[t]]
        print('  %d runs in %.0f s (%s; a run where the original faults is not an input: not compared), %d differences; branch directions covered %d/%d (%.1f%%)%s'
              % (sum(outcomes.values()), time.time() - t0, ', '.join('%s %d' % kv for kv in sorted(outcomes.items())), len(diffs), covered, need, pct,
                 '; uncovered: ' + ', '.join(missing[:12]) + (' ...' if len(missing) > 12 else '') if missing else ''))
        if used: print('  modelled library functions: ' + ', '.join(sorted(used)))
        ok = not diffs and covered == need and outcomes.get('ok', 0) > 0
        total_ok &= ok
        summary.append((fname, sum(outcomes.values()), covered, need, len(diffs), sorted(used)))
    if not summary: die('%s defines no function with a known original address' % unit, 3)
    if total_ok and record:
        sha = hashlib.sha1(open(base, 'rb').read()).hexdigest()[:12] if base else 'elf'
        vp = os.path.join(R, 'config/port_verified.tsv')
        new = not os.path.exists(vp)
        with open(vp, 'a') as f:
            if new: f.write('# unit\tmethod\tdate\tbase image\tfunction: runs, branch directions covered, modelled library functions (docs/PORT.md "Verifying attempts")\n')
            f.write('%s\tmipsdiff\t%s\t%s\t%s\n' % (unit, time.strftime('%Y-%m-%d'), sha,
                    '; '.join('%s: %d runs, %d/%d (%.0f%%)%s' % (n, r, c, t, 100.0 * c / t if t else 100, ', models ' + '+'.join(u) if u else '') for n, r, c, t, d, u in summary)))
        print('recorded in config/port_verified.tsv')
    print('VERIFIED' if total_ok else 'NOT VERIFIED')
    return 0 if total_ok else 1

# ---- validate --------------------------------------------------------------------------------------------------------------
def validate_captures():
    root = os.path.join(R if os.path.exists(os.path.join(R, 'build/fnstat')) else R, 'build/fnstat')
    caps = []
    for dp, dn, fn in os.walk(root):
        if 'before.bin' in fn and 'capture.json' in fn:
            c = json.load(open(os.path.join(dp, 'capture.json')))
            if not c.get('title', '').startswith('THE KING OF FIGHTERS'): continue     # the selftest's fake server
            caps.append((dp, c))
    bad = 0
    for dp, c in sorted(caps):
        name = c['name']; pc = sym_addr(name)
        regs = struct.unpack('<14I', open(os.path.join(dp, 'args.bin'), 'rb').read()[:56])
        before = open(os.path.join(dp, 'before.bin'), 'rb').read(); after = open(os.path.join(dp, 'after.bin'), 'rb').read()
        noise = open(os.path.join(dp, 'noise.bin'), 'rb').read() if os.path.exists(os.path.join(dp, 'noise.bin')) else None
        ram, spr = base_image(os.path.join(dp, 'before.bin'))
        m = EE(ram, spr); sp = regs[8]
        for r, v in zip((4, 5, 6, 7, 8, 9, 10, 11), regs[:8]): m.gpr[r] = ee.s32(v)
        for r, v in zip((12, 13, 14, 15), regs[10:14]): m.fpr[r] = v
        m.gpr[29] = sp; m.gpr[31] = ee.RETURN
        try:
            m.run(pc); st = 'ok'
        except Exception as e: st = '%s: %s' % (type(e).__name__, e)
        if st != 'ok': print('%-28s %s  %s' % (name, os.path.basename(dp), st)); bad += 1; continue
        img = bytes(ram[0x100000:]) + bytes(spr)
        code = range(CODE_LO - 0x100000, CODE_HI - 0x100000)   # the hook's entry words, restored from the ELF: not a write
        wrote = [i for i in range(len(img)) if img[i] != before[i] and i not in code and not (sp - 0x4000 - 0x100000 <= i < sp - 0x100000)]
        wrong = [i for i in wrote if img[i] != after[i] and not (noise and noise[i])]
        missed = [i for i in range(len(img)) if after[i] != before[i] and img[i] == before[i] and not (noise and noise[i]) and i not in code
                  and not (sp - 0x4000 - 0x100000 <= i < sp - 0x100000)]
        v0 = m.gpr[2] & M32; f0 = m.fpr[0]
        sig = None
        for d in ('src', 'nonmatching'):
            for f in os.listdir(os.path.join(R, d)):
                if f.endswith('.c') and re.search(r'\b' + re.escape(name) + r'\s*\(', open(os.path.join(R, d, f)).read()):
                    sig = signature(os.path.join(R, d, f), name) or sig
                    if sig: break
            if sig: break
        rt = sig[0] if sig else 'i'
        retbad = (rt == 'i' and v0 != c['v0'] & M32) or (rt == 'f' and f0 != c['f0'] & M32)
        ok = not wrong and not retbad
        bad += not ok
        print('%-28s %s  %s: wrote %d bytes, %d differ from PCSX2; returns %s %s; PCSX2 also changed %d bytes outside the call (background)'
              % (name, os.path.basename(dp), 'MATCH' if ok else 'DIFFERENT', len(wrote), len(wrong), rt,
                 ('0x%X' % (v0 if rt == 'i' else f0)) + ('' if not retbad else ' (PCSX2 0x%X)' % ((c['v0'] if rt == 'i' else c['f0']) & M32)), len(missed)))
        for i in wrong[:5]:
            a = 0x100000 + i if i < 0x1F00000 else SPR_BASE + i - 0x1F00000
            print('    0x%08X: interpreter %02X, PCSX2 %02X (before %02X)' % (a, img[i], after[i], before[i]))
    print('%d captures, %d bad' % (len(caps), bad))
    return bad

def validate_matched(n, seed):
    rnd = random.Random(seed)
    cf = [l.split('\t') for l in open(os.path.join(R, 'config/cfiles.tsv')) if not l.startswith('#')]
    units = [c[0] for c in cf if len(c) >= 2 and os.path.exists(os.path.join(R, 'src', c[0] + '.c'))]
    rnd.shuffle(units)
    bad = 0; done = 0
    ram0, spr0 = base_image(None)
    for u in units:
        if done >= n: break
        src = os.path.join(R, 'src', u + '.c'); obj = os.path.join(OUT, 'obj_matched', u + '.o')
        try: compile_cw(src, obj)
        except SystemExit: continue
        ext0 = bytearray(EXT_SIZE)
        try: funcs, info = link(obj, ext0, image=ram0)
        except SystemExit: print('%s: does not link' % u); bad += 1; continue
        for fname, apc in funcs.items():
            opc = sym_addr(fname)
            if opc is None or not (CODE_LO <= opc < CODE_HI): continue
            sig = signature(src, fname) or ('i', [])
            if bytes(ext0[apc - EXT_BASE:apc - EXT_BASE + 16]) == bytes(ram0[opc:opc + 16]) and False: pass
            res = []
            for k in range(20):
                args = [rnd.choice(INTERESTING) & M32 for _ in range(8)]; fargs = [fbits(rnd.choice(FLOATS)) for _ in range(8)]
                a = run_one(opc, ram0, spr0, ext0, args, fargs, max_steps=200_000)
                b = run_one(apc, ram0, spr0, ext0, args, fargs, max_steps=200_000)
                d = differences(Machine(bytearray(ram0), bytearray(spr0), ext0), a, b, sig[0], {})
                res.append((a.status, d))
            sts = sorted({s for s, d in res}); nd = sum(1 for s, d in res if d)
            bad += nd > 0; done += 1
            print('%-24s %-30s 20 runs: %s; %s' % (u, fname, ','.join(sts), 'agree' if not nd else '%d DIFFER: %s' % (nd, next(d for s, d in res if d)[0])))
    print('%d matched functions, %d disagree' % (done, bad))
    return bad

def main():
    a = sys.argv[1:]
    def opt(k, d=None):
        if k in a: i = a.index(k); v = a[i + 1]; del a[i:i + 2]; return v
        return d
    def flag(k):
        if k in a: a.remove(k); return True
        return False
    if not a: die(__doc__)
    cmd = a.pop(0)
    if cmd == 'validate':
        n = int(opt('--matched', '0')); seed = int(opt('--seed', '1')); caps = flag('--captures')
        if not caps and not n: caps = True; n = 40
        bad = (validate_captures() if caps else 0) + (validate_matched(n, seed) if n else 0)
        sys.exit(1 if bad else 0)
    if cmd == 'check':
        runs = int(opt('--runs', '2000')); base = opt('--base'); seed = int(opt('--seed', '1'))
        rec = flag('--record'); v = flag('-v'); alt = opt('--src')
        if alt and rec: die('--record verifies nonmatching/UNIT.c only')
        if base is None and os.path.exists(os.path.join(OUT, 'base.bin')): base = os.path.join(OUT, 'base.bin')
        if len(a) != 1: die(__doc__)
        sys.exit(check(a[0], runs, base, seed, rec, v, alt))
    if cmd == 'snapshot':
        slot = int(opt('--slot', '28011')); sock = opt('--socket')
        sys.path.insert(0, os.path.join(R, 'scripts/fnstat')); sys.dont_write_bytecode = True
        import pine
        if len(a) != 1: die(__doc__)
        p = pine.Pine(slot=slot, path=sock)
        title = p.title()
        print('PCSX2 is running: %s' % title)
        if not title.startswith('THE KING OF FIGHTERS'): die('not KOF XI (%r)' % title, 1)
        imgs = []
        for k in (1, 2):
            t = time.time(); imgs.append(p.read(0x100000, 0x1F00000) + p.read(SPR_BASE, SPR_SIZE))
            print('  read %d: %.1f s' % (k, time.time() - t))
        if imgs[0] != imgs[1]:
            n = sum(1 for i in range(0, len(imgs[0]), 4096) if imgs[0][i:i + 4096] != imgs[1][i:i + 4096])
            die('the two reads differ in %d pages: pause PCSX2 (System > Pause) and run it again' % n, 1)
        open(a[0], 'wb').write(imgs[0])
        print('wrote %s (%d bytes, sha1 %s)' % (a[0], len(imgs[0]), hashlib.sha1(imgs[0]).hexdigest()))
        sys.exit(0)
    die(__doc__)

if __name__ == '__main__':
    main()
