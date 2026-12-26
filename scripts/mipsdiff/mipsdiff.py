#!/usr/bin/env python3
"""mipsdiff: verify a non-matching attempt against the original by running both in one R5900 interpreter (scripts/mipsdiff/ee.py).
Decision of 2026-12-19 (docs/PORT.md 'Verifying attempts'): an attempt may run in the port once it passes here; functions that touch
hardware registers, COP0 or syscalls stay on fnstat.

  mipsdiff.py validate [--captures] [--matched N] [--seed S]
      the interpreter's own checks: every real PCSX2 capture in build/fnstat (the interpreter's run of the original from before.bin
      must write what PCSX2 wrote and return what it returned), and N matched units linked from their CodeWarrior objects
      (identical code: every run must agree trivially, which exercises the linker and the harness)
  mipsdiff.py check UNIT [--runs BUDGET (default 200000; stops early once every direction is covered after max(500, 1000 x branches), at most 20000)] [--base IMAGE ...] (repeatable: runs alternate between the images, coverage is combined) [--seed S] [--record] [-v] [--src FILE (another source, e.g. a planted bug)] [--no-opaque-list (ignore config/port_opaque.tsv)]
      the attempt nonmatching/UNIT.c compiled with CodeWarrior and linked at 0x02000000, against the original at its address, on the
      base image (a PCSX2 RAM snapshot: RAM 0x100000-0x2000000 then the scratchpad, fnstat's layout; default
      build/mipsdiff/base.bin) with randomised arguments and randomised bytes among those the original reads; runs are kept when
      they reach a new branch direction of the original (coverage-guided). Verified: every run equal and every reachable branch
      direction of the original covered; --record then appends the unit to config/port_verified.tsv (method, runs, coverage).
  mipsdiff.py recheck KEY... | --stale [--dry-run]
      re-run a recorded check with the arguments it was recorded with (config/port_recipes.tsv, written by every check --record), --record
      included; --stale: every STALE row of scripts/portstale.py. A row recorded before recipes existed: its bases are found by their recorded
      sha1 under build/mipsdiff/ and the default budget is used, with a warning (an --argseed file or --runs it needed is not known). A recipe
      whose base images or argument logs are not present in this checkout is not run: it names the missing files. Argument logs are
      tracked in config/mipsdiff/arglog/ (`arglog:` lines only); memory images stay local under build/mipsdiff/.
  mipsdiff.py snapshot OUT [--slot N | --socket PATH]
      reads EE RAM and the scratchpad from a paused PCSX2 over PINE (twice; refuses if the reads differ, i.e. the game was not
      paused) into OUT; the PINE connection is fnstat's (--slot/--socket as for fnstat.py capture)
Exit: 0 verified / validation passed, 1 a difference or uncovered branches, 2 usage, 3 not verifiable here (hardware, unsupported).
"""
import collections, glob, json, os, random, re, struct, subprocess, sys, hashlib, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ee, argseed, neverwritten
# scripts/ goes last: it holds dis.py, which would shadow the standard dis module (traceback -> inspect -> dis)
sys.path.append(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
import portstale
RECIPE_ARGS = []   # the check arguments of this run, saved by --record (config/port_recipes.tsv)
from ee import EE, M64, M32, RAM_SIZE, EXT_BASE, EXT_SIZE, SPR_BASE, SPR_SIZE

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ELF = os.path.join(R, 'orig/SLPS_256.60')
CODE_LO, CODE_HI = 0x100000, 0x358400          # game and library code (config/splat.yaml: data starts at 0x358400)
RODATA = (0x3D4700, 0x405700)                  # .rodata (splat.yaml file 0x2D4800-0x305800): constant, never an input
OUT = os.path.join(R, 'build/mipsdiff')
PROGRESS_EVERY = int(os.environ.get('MIPSDIFF_PROGRESS', 2000))   # check: a progress line every this many iterations (flushed)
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
# libcdvd as the port has it (port/sdk/cdvd.c): reads are synchronous sector copies from the user's disc image, read in place
# through port/local.cfg (`iso = PATH`) after the sha1 check (the port's build/port/sha1.cache, same key); never copied. Both sides
# get the same sectors, so a loader's result (a pack split, a decompressed file) is compared on real data instead of zeros.
ISO_SHA1 = '5df730fae1e8f13294cd497f2b0939497038033e'
_disc = None
def disc():
    global _disc
    if _disc is None:
        cfg = os.path.join(R, 'port/local.cfg'); path = None
        if os.path.exists(cfg):
            for l in open(cfg):
                m_ = re.match(r'\s*iso\s*=\s*(.+?)\s*$', l)
                if m_ and not l.startswith('#'): path = m_.group(1)
        if not path: raise ee.Unsupported('sceCdRead: no `iso = ...` in port/local.cfg')
        st = os.stat(path); key = '%s %d %d %d' % (path, st.st_size, int(st.st_mtime), st.st_ino)
        cache = os.path.join(R, 'build/port/sha1.cache'); got = None
        if os.path.exists(cache):
            for l in open(cache):
                if l.startswith(key + ' '): got = l[len(key) + 1:].strip()
        if got is None:
            h = hashlib.sha1()
            with open(path, 'rb') as f:
                for b in iter(lambda: f.read(1 << 22), b''): h.update(b)
            got = h.hexdigest()
            os.makedirs(os.path.dirname(cache), exist_ok=True)
            with open(cache, 'a') as f: f.write('%s %s\n' % (key, got))
        if got != ISO_SHA1: raise ee.Unsupported('sceCdRead: %s has sha1 %s, expected %s' % (path, got, ISO_SHA1))
        _disc = open(path, 'rb')
    return _disc
def _cd_read(m):                        # sceCdRead(lsn, nsect, buf, mode): 1 = accepted; past the image: GetError 0x30
    lsn, n, buf = m.gpr[4] & M32, m.gpr[5] & M32, m.gpr[6] & M32
    f = disc(); f.seek(lsn * 2048); data = f.read(n * 2048)
    if len(data) != n * 2048: m.cd_err = 0x30; m.gpr[2] = 1; return
    for k in range(0, len(data), 2048):  # journaled like any write (undone after the run)
        bm, bo = m._where(buf + k, 2048)
        if m.undo is not None: m.undo.append((bm, bo, bytes(bm[bo:bo + 2048]), (buf + k) & M32))
        bm[bo:bo + 2048] = data[k:k + 2048]
    m.cd_err = 0; m.gpr[2] = 1
def _cd_error(m): m.gpr[2] = getattr(m, 'cd_err', 0)
def _lz(m):                             # file_decompressLz (0x1A43F0, matched; src/fun_001a43f0.c): too slow interpreted on a
    """the same byte loop as the original, on live memory (an overlapping source reads what was already written, as on the EE);
    the written range is journaled. Checked against the interpreted original on DEMO\\OPENING.GRC (docs/PORT.md)."""
    src, dst0 = m.gpr[4] & M32, m.gpr[5] & M32   # 12 MB file (DEMO\OPENING.GRC: past the 2M step cap)
    sm, so = m._where(src, 1); dm, do = m._where(dst0, 1)
    old = bytearray(); n = 0; i = so
    def put(v):
        nonlocal n
        if do + n >= len(dm): raise ee.Fault('bad address 0x%08X' % (dst0 + n))
        old.append(dm[do + n]); dm[do + n] = v; n += 1
    try:
        while True:
            c = sm[i]
            if c & 0xC0 == 0xC0:
                cnt = c & 0x3F
                if cnt == 0: break
                if cnt == 1: put(sm[i + 1])
                else:
                    off = sm[i + 1]
                    for _ in range(cnt):
                        j = n - off
                        put(dm[do + j] if do + j >= 0 else m.rd(dst0 + j, 1))
                i += 2
            else: put(c); i += 1
    except IndexError: raise ee.Fault('bad address (file_decompressLz past its buffer)')
    finally:
        if m.undo is not None and old: m.undo.append((dm, do, bytes(old), dst0))
    m.gpr[2] = n
MODELS.update({
    0x1A43F0: ('file_decompressLz', _lz),
    0x11C3A8: ('sceCdRead', _cd_read),
    0x11C658: ('sceCdGetError', _cd_error),
    0x11C188: ('sceCdDiskReady', lambda m: m.gpr.__setitem__(2, 2)),   # 2 = ready
    0x11B970: ('sceCdSync', lambda m: m.gpr.__setitem__(2, 0)),        # 0 = every read has completed
})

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

def opaque_model(addr, name):
    """an opaque library function: records (address, argument registers) in m.trace, stack addresses as 'stack' (the two frames
    differ), and returns the next value of the input's 'rets' list (0 when it runs out), or with a preset's {function: values} the
    function's next value (the last repeating)"""
    def f(m):
        args = []
        for r in arity(addr, m):
            v = m.gpr[r] & M32
            args.append('stack' if STACK_SP - STACK_WINDOW <= v < STACK_SP + 0x400 else v)
        m.trace.append((addr, tuple(args)))
        if isinstance(m.rets, dict):                     # a preset's per-function values (ret@FUNC=...): the last one repeats
            vs = m.rets.get(addr, ()); k = m.nret_f.get(addr, 0); m.nret_f[addr] = k + 1
            m.gpr[2] = ee.s32(vs[min(k, len(vs) - 1)]) if vs else 0
        else:
            m.gpr[2] = ee.s32(m.rets[m.nret]) if m.nret < len(m.rets) else 0
        m.nret += 1
    return (name, f)

# argument counts of EE kernel calls by number (the i-versions are -N), from their prototypes; any other number reads a0-a3
SYSCALL_ARGS = {2: 3, 16: 4, 17: 2, 18: 4, 19: 2, 20: 1, 21: 1, 22: 1, 23: 1, 32: 1, 33: 1, 34: 2, 35: 0, 36: 0, 37: 1, 41: 2,
                43: 1, 47: 0, 48: 2, 50: 0, 51: 1, 52: 1, 62: 0, 64: 1, 65: 1, 66: 1, 67: 1, 68: 1, 69: 1, 70: 1, 71: 2, 72: 2,
                100: 1, 124: 2}
ARG_REGS = range(4, 12)                     # a0-a3, t0-t3 (EABI argument registers)
CALL_KILL = set(range(2, 16)) | {24, 25}     # registers a callee may leave changed (v0-v1, a0-t7, t8-t9)

def insn_regs(w):
    """(GPRs read, GPRs written for certain) of one instruction (EE). A conditional write (movz/movn) is a read, not a kill."""
    op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; fn = w & 63
    if op == 0:
        if fn == 12: return [4, 5, 6, 7], []                     # syscall reads a0-a3
        if fn == 8: return [rs], []                              # jr
        if fn == 9: return [rs], [rd]                            # jalr
        if fn in (0x0A, 0x0B): return [rs, rt, rd], []           # movz/movn
        if fn in (0x11, 0x13): return [rs], []                   # mthi/mtlo
        return [rs, rt], [rd]
    if op == 1 or op in (6, 7, 22, 23): return [rs], []
    if op in (2, 3): return [], []
    if op in (4, 5, 20, 21): return [rs, rt], []
    if op in (8, 9, 10, 11, 12, 13, 14, 24, 25, 30, 32, 33, 35, 36, 37, 39, 55): return [rs], [rt]
    if op == 15: return [], [rt]                                 # lui
    if op in (26, 27, 34, 38): return [rs, rt], [rt]             # ldl/ldr/lwl/lwr merge into rt
    if op in (31, 40, 41, 42, 43, 44, 45, 46, 63): return [rs, rt], []
    if op in (47, 49, 51, 53, 54, 57, 61, 62): return [rs], []   # cache, pref, COP1/COP2 loads and stores: the base register
    if op == 16: return ([rt], []) if rs == 4 else ([], [rt]) if rs == 0 else ([], [])
    if op in (17, 18):
        if rs in (4, 5, 6): return [rt], []                      # mtc1/ctc1, qmtc2/ctc2
        if rs in (0, 1, 2): return [], [rt]                      # mfc1/cfc1, qmfc2/cfc2
        return [], []
    if op == 28: return [rs, rt], [rd]                           # MMI
    return [rs, rt], []

# varargs library functions whose variadic slots a call consumes can be read from a constant argument at the call site
# (arity: a call inside the scanned function's body); every other varargs function counts all its variadic registers
VARARGS_RULES = {
    0x10F948: ('fmt', 4),     # scePrintf(fmt, ...)
    0x1284A8: ('fmt', 4),     # printf(fmt, ...)
    0x1297C8: ('fmt', 5),     # sprintf(buf, fmt, ...)
    0x112170: ('open', 5),    # sceOpen(name, flags, ...): the mode is a slot only with SCE_CREAT (0x200). Checked 2026-12-26 in the
                              # library code: the EE copies the mode into the RPC packet (+16) on every open, and the IOP's FILEIO
                              # (the disc's IOPRP310.IMG) passes it to IOMAN open on every open too, so the device driver decides;
                              # the only constant-name sceOpen calls of the game code are rom0:ROMVER (0x100454, 0x2FC96C,
                              # O_RDONLY), and ROMDRV's open never reads its mode argument. A new device opened without SCE_CREAT
                              # would need this rechecked.
}

_varargs = {}
def varargs_regs(f, m):
    """a varargs function's variadic registers: the a1-t3 it stores to its own frame in its first 24 instructions (the
    va_list save area), if t3 is among them; else []"""
    if f not in _varargs:
        sp_ = []
        for pc in range(f, min(func_end(f), f + 96), 4):
            w = int.from_bytes(m.ram[pc:pc + 4], 'little')
            if (w >> 26) in (31, 43, 63) and (w >> 21) & 31 == 29 and 5 <= (w >> 16) & 31 <= 11: sp_.append((w >> 16) & 31)
        _varargs[f] = sorted(set(sp_)) if 11 in sp_ else []
    return _varargs[f]

def fmt_slots(m, a):
    """the argument slots a printf-style format string at `a` consumes (each conversion one, `*` widths too), None if it
    is not a readable NUL-terminated string"""
    try:
        b = bytes(m.ram[a:a + 1024]); b = b[:b.index(0)]
    except (ValueError, IndexError): return None
    n = 0; i = 0
    while i < len(b):
        if b[i] == 0x25:
            i += 1
            if i < len(b) and b[i] == 0x25: i += 1; continue
            while i < len(b) and chr(b[i]) not in 'diouxXcsfeEgGpnaA':
                if b[i] == 0x2A: n += 1
                i += 1
            n += 1
        i += 1
    return n

def consts_at(f, wd, succ, reg, at):
    """the constant values register `reg` can hold just after the instruction at `at` (a delay slot) on every path from the
    entry of f, or None if any path leaves it unknown (more than 8 values: unknown)"""
    U = 'u'
    def step(pc, v):
        w = wd[pc]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
        if op == 15 and rt == reg: return frozenset([(w & 0xFFFF) << 16])
        if op in (9, 13) and rt == reg:
            if op == 9 and rs == 0: return frozenset([((w & 0xFFFF) ^ 0x8000) - 0x8000 & M32])   # li
            if op == 13 and rs == 0: return frozenset([w & 0xFFFF])
            if rs != reg or v == U: return U
            imm = ((w & 0xFFFF) ^ 0x8000) - 0x8000 if op == 9 else w & 0xFFFF
            return frozenset(((x + imm) if op == 9 else (x | imm)) & M32 for x in v)
        r, d = insn_regs(w)
        return U if reg in d else v
    st = {f: U}; work = [f]; out = {}
    while work:
        k = work.pop()
        v = st[k]
        if isinstance(k, int): o = step(k, v)
        else: o = U if k[0] == 'call' else v
        out[k] = o
        for s_ in succ.get(k, []):
            old = st.get(s_)
            nv = o if old is None else (U if U in (old, o) else old | o)
            if nv != U and len(nv) > 8: nv = U
            if nv != old: st[s_] = nv; work.append(s_)
    v = out.get(at)
    return None if v is None or v == U else sorted(v)

_VA_SPILL_NOREAD = False      # True: the interim scan of 2026-12-26 01:20-02:30 (variadic spills not reads), for comparisons only
_arity = {}
def arity(f, m, _busy=None):
    """the argument registers (a0-t3) the function reads on some path before any write to them: backward liveness over its
    control flow (delay slots, likely branches, jump tables and other register jumps: any instruction of the function; a jal
    reads its callee's arguments and leaves the caller-saved registers changed; a j out of the function is a tail call that
    reads its target's arguments; a syscall reads its SYSCALL_ARGS count, a0-a3 for other numbers). Registers no path reads are not arguments (the caller leaves
    anything there). A varargs function's spills of a1-t3 to its frame count as reads: an opaque call never runs the body,
    so the variadic values are compared only as registers (the conservative side: leftovers there show as differences).
    Inside the scan, a call to a varargs function of VARARGS_RULES with the deciding argument constant on every path
    (a format string, sceOpen's flags) reads only the slots it consumes (consts_at, fmt_slots).
    Before 2026-12-26 a linear scan (arity_linear) was used."""
    if f in _arity: return _arity[f]
    busy = _busy if _busy is not None else set()
    if f in busy: return []                       # recursion: the cycle adds nothing new
    busy.add(f)
    end = func_end(f); pcs = list(range(f, end, 4))
    wd = {pc: int.from_bytes(m.ram[pc:pc + 4], 'little') for pc in pcs}
    use, kill, succ = {}, {}, {}; vcalls = []
    def bits(rs_): return sum(1 << r for r in rs_ if 4 <= r <= 11)
    va0 = _VA_SPILL_NOREAD and varargs_regs(f, m)
    for pc in pcs:
        w = wd[pc]; r, d = insn_regs(w)
        if va0 and (w >> 26) in (31, 43, 63) and (w >> 21) & 31 == 29 and (w >> 16) & 31 in va0: r = [29]
        if w >> 26 == 0 and w & 63 == 12:           # syscall: the number from a `li v1, N` just before it
            for q in (pc - 4, pc - 8, pc - 12):
                if q < f: break
                x = wd[q]
                if x >> 26 in (9, 13) and (x >> 21) & 31 == 0 and (x >> 16) & 31 == 3:
                    n = abs(((x & 0xFFFF) ^ 0x8000) - 0x8000) if x >> 26 == 9 else x & 0xFFFF
                    if n in SYSCALL_ARGS: r = list(range(4, 4 + SYSCALL_ARGS[n]))
                    break
        use[pc] = bits(r); kill[pc] = bits(d); succ[pc] = [pc + 4] if pc + 4 < end else []
    for pc in pcs:
        w = wd[pc]; op = w >> 26; fn = w & 63; ds = pc + 4
        if ds >= end and op in (1, 2, 3, 4, 5, 6, 7, 20, 21, 22, 23) or (op == 0 and fn in (8, 9) and ds >= end): continue
        tgt = pc + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4
        likely = op in (20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (2, 3, 18, 19))
        if op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (0, 1, 2, 3, 16, 17, 18, 19)):
            tl = [tgt] if f <= tgt < end else []
            if likely: succ[pc] = [ds, pc + 8] if pc + 8 < end else [ds]; succ[ds] = tl
            else: succ[ds] = tl + ([pc + 8] if pc + 8 < end else [])
        elif op == 2:
            t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
            if f <= t < end: succ[ds] = [t]
            else: succ[ds] = []; use[('tail', pc)] = bits(arity(t, m, busy)); kill[('tail', pc)] = 0; succ[ds] = [('tail', pc)]; succ[('tail', pc)] = []
        elif op == 3 or (op == 0 and fn == 9):
            c = ('call', pc); cal = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
            use[c] = bits(arity(cal, m, busy)) if op == 3 else 0
            if op == 3 and cal in VARARGS_RULES and varargs_regs(cal, m): vcalls.append((c, cal, pc))
            kill[c] = bits(CALL_KILL); succ[c] = [pc + 8] if pc + 8 < end else []; succ[ds] = [c]
        elif op == 0 and fn == 8:
            succ[ds] = [] if ((w >> 21) & 31) == 31 else list(pcs)     # jr ra: return; another register: a jump table
        elif op == 0 and fn == 13: succ[pc] = []                       # break
    # a call to a varargs function: its spills of the variadic registers read only the slots the format consumes, when the
    # format register (the last fixed one) holds a constant string address on every path to the call (forward constant
    # propagation of that register: lui, addiu/ori on it; anything else, a call or the entry: unknown); else all of them
    for c, cal, jpc in vcalls:
        vr = varargs_regs(cal, m); kind, fr = VARARGS_RULES[cal]
        vals = consts_at(f, wd, succ, fr, jpc + 4)
        if vals is None: continue
        if kind == 'fmt': slots = [fmt_slots(m, a & 0x1FFFFFFF) for a in vals]
        else: slots = [1 if a & 0x200 else 0 for a in vals]
        if any(x is None for x in slots): continue
        keep = set(vr[:max(slots)])
        use[c] = sum(1 << r for r in range(4, 12) if use[c] >> r & 1 and (r not in vr or r in keep))
    live = {k: 0 for k in succ}
    order = sorted(succ, key=lambda k: k if isinstance(k, int) else k[1] + 6, reverse=True)
    changed = True
    while changed:
        changed = False
        for k in order:
            out = 0
            for s_ in succ[k]: out |= live.get(s_, 0)
            v = use.get(k, 0) | (out & ~kill.get(k, 0))
            if v != live[k]: live[k] = v; changed = True
    busy.discard(f)
    _arity[f] = [r for r in ARG_REGS if live.get(f, 0) >> r & 1]
    return _arity[f]

def arity_linear(f, m, lui=True):
    """the scan used before 2026-12-26 (program order over the body; lui=False: before the lui fix): for comparisons"""
    read, written = [], set()
    for pc in range(f, func_end(f), 4):
        w = int.from_bytes(m.ram[pc:pc + 4], 'little'); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31
        srcs = []; dst = None
        if op == 0:
            if (w & 63) == 12: srcs = [4, 5, 6, 7]
            else: srcs = [rs, rt]; dst = rd
        elif op in (8, 9, 10, 11, 12, 13, 14, 24, 25) or 32 <= op <= 39 or op in (55, 30): srcs = [rs]; dst = rt
        elif op in (40, 41, 42, 43, 46, 63, 31, 44, 45): srcs = [rs, rt]
        elif op in (4, 5, 20, 21): srcs = [rs, rt]
        elif op in (1, 6, 7, 22, 23): srcs = [rs]
        elif op == 28: srcs = [rs, rt]; dst = rd
        elif op == 15 and lui: dst = rt
        elif op == 17 and rs == 4: srcs = [rt]
        for r in srcs:
            if 4 <= r <= 11 and r not in written and r not in read: read.append(r)
        if dst is not None: written.add(dst)
    return sorted(read)

def is_clock_key(x):
    """an MMIO-log read key that is a clock: a timer register or COP0 Count (clock-input mode)"""
    return x == ee.COUNT_KEY or ee.CLOCK_LO <= x < ee.CLOCK_HI

def regname(x):
    return 'COP0-Count' if x == ee.COUNT_KEY else '0x%X' % x

def is_clock(detail):
    """a hardware access that reads a clock: Timer 0-3 registers or COP0 Count (decision A: such functions stay on fnstat)"""
    m = re.search(r'hardware register 0x([0-9A-F]+)', detail)
    if m and 0x10000000 <= int(m.group(1), 16) < 0x10002000: return True
    m = re.search(r'COP0 instruction 0x([0-9A-F]+)', detail)
    return bool(m and (int(m.group(1), 16) >> 11) & 31 == 9)

def genuine_hw(ram, pc, detail, inp=None):
    """the hardware access is the library function's own I/O, not a wild pointer: a syscall or COP0 instruction, a function
    that builds a hardware register page (lui 0x1000-0x12FF) itself, or a word-aligned EE register reached on an input
    without memory mutations (a channel address from a library table, e.g. sceDmaGetChan's)"""
    if 'syscall' in detail or 'COP0' in detail: return True
    mm = re.search(r'hardware register 0x([0-9A-F]+)', detail)
    if mm and not int(mm.group(1), 16) & 3 and inp is not None:
        # a word-aligned EE register: the library's own I/O unless the input planted the address (a mutated word now holding a
        # hardware address: then a mutated pointer led there, a wild run)
        def word(a):
            a &= ~3
            return sum(((inp["mem"][a + k] if a + k in inp["mem"] else ram[a + k]) << (8 * k)) for k in range(4)) if 0x100000 <= a < len(ram) - 4 else 0
        if not any(0x10000000 <= word(x) < 0x13000000 for x in inp['mem'] if isinstance(x, int)): return True
    f0 = func_start(pc)
    for q in range(f0, func_end(f0), 4):
        w = int.from_bytes(ram[q:q + 4], 'little')
        if w >> 26 == 15 and 0x1000 <= (w & 0xFFFF) < 0x1300: return True
    return False

def library_map(tree):
    """1 for each code word that is library code: outside every game unit and outside the function under test's call tree"""
    mp = bytearray(b'\1') * ((CODE_HI - CODE_LO) >> 2)
    in_game(0)
    for lo_, hi_ in _game + [(t, func_end(t)) for t in tree]:
        a0, a1 = max(lo_, CODE_LO), min(hi_, CODE_HI)
        if a0 < a1: mp[(a0 - CODE_LO) >> 2:(a1 - CODE_LO) >> 2] = bytes((a1 - a0) >> 2)
    return mp

_game = None
def in_game(a):
    """inside a game unit (matched C or an attempt): such code is never made opaque"""
    global _game
    if _game is None:
        _game = []
        for l in open(os.path.join(R, 'config/cfiles.tsv')):
            p = l.rstrip('\n').split('\t')
            if len(p) >= 3 and p[1].startswith('0x'): _game.append((int(p[1], 16), int(p[2], 16)))
        for f in os.listdir(os.path.join(R, 'nonmatching')):
            mm = re.match(r'fun_00([0-9a-f]{6})\.c$', f)
            if mm: a0 = int(mm.group(1), 16); _game.append((a0, func_end(a0)))
    return any(lo <= a < hi for lo, hi in _game)

def func_start(a):
    func_end(a)
    import bisect
    i = bisect.bisect_right(_labels, a) - 1
    return _labels[i]

# ---- one call ---------------------------------------------------------------------------------------------------------------
class Result:
    def __init__(self, status, detail='', mem=None, regs=None, steps=0, models=(), trace=(), hwpc=None):
        self.status, self.detail, self.mem, self.regs, self.steps, self.models = status, detail, mem, regs, steps, set(models)
        self.trace, self.hwpc = list(trace), hwpc

class Machine:
    """one base image shared by every run: a run journals its writes (and the input mutation's) and undoes them afterwards"""
    def __init__(self, ram, spr, ext):
        self.ram, self.spr, self.ext = ram, spr, ext
        self.m = EE(ram, spr, ext); self.m.models = MODELS; self.m.syscalls = SYSCALLS
        self.opaque = {}                                 # pc -> (name, model): library functions made opaque (opaque_model)
        self.libmap = None                               # set by check: library code words (1), game code and the function under test (0)
        self.clock_input = False                         # set by check: timer/COP0 Count reads in game code are inputs (+clock-input)

    def run(self, pc, args, fargs, mem=None, cover=None, fn_range=None, fn_reads=None, reads=None, max_steps=2_000_000, cmplog=None, stackargs=()):
        m = self.m
        m.cmplog = cmplog; m.prov = {}
        for regs in (m.gpr, m.gprh, m.fpr): regs[:] = [0] * 32      # in place: decoded instructions hold these lists
        m.lo = m.hi = m.lo1 = m.hi1 = m.acc = m.fcc = m.sa = 0
        m.vf[:] = [[0, 0, 0, 0] for _ in range(32)]; m.vf[0] = [0, 0, 0, 0x3F800000]   # VU0: in place too (decoded COP2 holds m.vf)
        m.vacc = [0, 0, 0, 0]; m.vq = 0; m.vq_pending = False; m.vstatus = m.vmac = m.vclip = 0; m.vu_edge = {}; m.vu_ops = 0
        m.status = 0x70030C13; m.sema_next = 1; m.poll_n = 0; m.poll_fail = (mem or {}).get('poll', 0); m.models = {**MODELS, **self.opaque}; m.steps = 0; m.max_steps = max_steps; m.models_used = set()
        m.cover = cover; m.fn_range = fn_range; m.fn_reads = fn_reads; m.reads = reads
        m.undo = []
        m.lib_entry = 0
        m.mmio = {'log': [], 'base': {}, 'seq': (mem or {}).get('io', {}), 'n': {}, 'stack': (STACK_SP - STACK_WINDOW, STACK_SP + 0x400), 'clock': self.clock_input}
        for a, v in (mem or {}).items():
            if not isinstance(a, int): continue
            if ee.MMIO_LO <= ee.phys(a) < ee.MMIO_HI: m.mmio['base'][ee.phys(a)] = v   # an EE register's value as read (MMIO log)
            else: m.wr(a, 1, v)                           # the input's byte changes, journaled like any write
        fill = (mem or {}).get('stackfill')
        if fill is not None:                                   # the stack window prefilled (uninitialised-read sensitivity), journaled
            bm, bo = m._where(STACK_SP - STACK_WINDOW, 1)
            m.undo.append((bm, bo, bytes(bm[bo:bo + STACK_WINDOW]), STACK_SP - STACK_WINDOW)); bm[bo:bo + STACK_WINDOW] = bytes([fill]) * STACK_WINDOW
        sp0 = STACK_SP                                # a pointer argument into the stack window (a caller's stack buffer, from a
        for v in args:                                # snapshot seed) lies in the caller's frame, so above the entry sp, as in a real
            v &= 0xFFFFFFFF                           # call: otherwise the callee's own frame would overlap it
            if STACK_SP - STACK_WINDOW + 0x4000 <= v < STACK_SP: sp0 = min(sp0, v & ~15)
        for k, v in enumerate(stackargs):             # arguments past the 8 integer / 8 float registers (EABI): 8-byte slots at the
            v &= 0xFFFFFFFF                           # entry sp in parameter order, the word sign-extended (CodeWarrior's callers sw
            for b_ in range(8): m.wr(sp0 + 8 * k + b_, 1, ((v | (0xFFFFFFFF00000000 if v >> 31 else 0)) >> (8 * b_)) & 255)   # the low word)
        nin = len(m.undo)
        status, detail = 'ok', ''; hwpc = None; hwentry = 0; m.lib_entry = 0; m.libmap = self.libmap
        m.trace = []; m.rets = (mem or {}).get('rets', ()); m.nret = 0; m.nret_f = {}; m.cd_err = 0
        m.stack_win = (STACK_SP - STACK_WINDOW, STACK_SP); m.stack_written = set(); m.uninit = 0
        try:
            m.call(pc, args, fargs, sp=sp0)
        except ee.Hardware as e: status, detail = 'hardware', str(e); hwpc = m.cur_pc; hwentry = m.lib_entry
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
        r = Result(status, detail, written, regs, m.steps, m.models_used, m.trace, hwpc); r.uninit = m.uninit; r.uninit_pc = m.uninit_pc; r.hwentry = hwentry
        r.mmio = m.mmio['log']; r.mmio_reads = dict(m.mmio['n']); m.mmio = None
        r.vu_edge = dict(m.vu_edge); r.vu_ops = m.vu_ops
        return r

    def byte(self, a, mem):
        if a in (mem or {}): return mem[a]
        if ee.MMIO_LO <= ee.phys(a) < ee.MMIO_HI: return 0     # an EE register read in MMIO-log mode: 0 unless the input sets it
        bm, bo = self.m._where(a, 1); return bm[bo]

def differences(mach, a, b, rtype, mem, code=None, stats=None, fmap=None):
    """a, b: Results of the original and the attempt on the same input. What differs (empty: equal). `code`: ((lo, hi) of the
    original function, (lo, hi) of the attempt's code): an aligned word holding an address inside the original function on one
    side and inside the attempt on the other is a code address (a saved return address copied into data) and counts as equal;
    stats['codewords'] counts them. `fmap`: {original entry: attempt entry} of the unit's functions: an aligned word holding a
    function's original entry on one side and its attempt entry on the other is a pointer to that function (a callback the unit
    passes, e.g. net_findRoomInit's FUN_0034f360) and counts as equal; stats['funcptrs'] counts them."""
    if a.status != b.status: return ['outcome: original %s %s / attempt %s %s' % (a.status, a.detail, b.status, b.detail)]
    if a.status in ('hardware', 'unsupported', 'timeout'): return []
    out = []
    if a.trace != b.trace:
        k = next((i for i, (x, y) in enumerate(zip(a.trace, b.trace)) if x != y), min(len(a.trace), len(b.trace)))
        out.append('opaque library calls differ at call %d: original %s / attempt %s' % (k, a.trace[k:k + 1], b.trace[k:k + 1]))
    if a.mmio != b.mmio:                                   # EE register writes (MMIO log): the same writes in the same order
        k = next((i for i, (x, y) in enumerate(zip(a.mmio, b.mmio)) if x != y), min(len(a.mmio), len(b.mmio)))
        f_ = lambda e: '0x%X/%d=%s' % (e[0], e[1], e[2] if e[2] == 'stack' else '0x%X' % e[2])
        out.append('EE register writes differ at write %d of %d/%d: original %s / attempt %s' % (k, len(a.mmio), len(b.mmio),
                   ' '.join(map(f_, a.mmio[k:k + 1])) or '-', ' '.join(map(f_, b.mmio[k:k + 1])) or '-'))
    d = []
    for addr in sorted(set(a.mem) | set(b.mem)):
        x = a.mem.get(addr); y = b.mem.get(addr)
        if x is None: x = mach.byte(addr, mem)
        if y is None: y = mach.byte(addr, mem)
        if x != y: d.append((addr, x, y))
    if d and (code or fmap):
        (olo, ohi), (alo, ahi) = code or ((0, 0), (0, 0))
        def word(res, w): return int.from_bytes(bytes(res.mem[w + k] if w + k in res.mem else mach.byte(w + k, mem) for k in range(4)), 'little')
        keep = []; skip = set()
        for addr, x, y in d:
            w = addr & ~3
            if w in skip: continue
            if olo <= word(a, w) < ohi and alo <= word(b, w) < ahi:
                skip.add(w)
                if stats is not None: stats['codewords'] = stats.get('codewords', 0) + 1
                continue
            if fmap and fmap.get(word(a, w)) == word(b, w):
                skip.add(w)
                if stats is not None: stats['funcptrs'] = stats.get('funcptrs', 0) + 1
                continue
            keep.append((addr, x, y))
        d = keep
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

_unreach = None
def unreachable():
    """config/port_unreachable.tsv: branch directions of the original that no valid input reaches, each with its reason"""
    global _unreach
    if _unreach is None:
        _unreach = {}
        p = os.path.join(R, 'config/port_unreachable.tsv')
        if os.path.exists(p):
            for l in open(p):
                c = l.rstrip('\n').split('\t')
                if len(c) >= 3 and not c[0].startswith('#'): _unreach[(int(c[0], 16), 1 if c[1] == 'taken' else 0)] = c[2]
    return _unreach

def record_uninit(unit, uninit_all, sha):
    """config/port_uninit.tsv: every uninitialised stack read site seen (function, pc, side, evidence, decision, reason).
    Evidence is refreshed; a decision already made is kept. A site of the original whose value never reaches a result
    (fill 0x00 and 0xFF give identical results) is decided 'unused' automatically; any other needs a human decision: what the
    PS2 leaves there (an fnstat capture), recorded as zero / value V / unused, with the reason."""
    p = os.path.join(R, 'config/port_uninit.tsv')
    head = '# function\tpc\tside\tevidence (mipsdiff runs, fill-sensitive, differences set aside, base)\tdecision (unused / zero / value V / ?)\treason\tsource for side attempt (path@sha1-12, scripts/portstale.py)\n'
    rows = {}
    if os.path.exists(p):
        for l in open(p):
            if l.startswith('#') or not l.strip(): continue
            c = l.rstrip('\n').split('\t') + [''] * 7
            rows[(c[0], c[1], c[2])] = c[:7]
    for fname, sites in uninit_all:
        orig_pcs = {u for u, sd, *_ in sites if sd == 'original'}
        for k in [k for k in rows if k[0] == fname and k[2] == 'attempt' and int(k[1], 16) in orig_pcs]: del rows[k]
        for upc, side, n_, sens, sa in sites:
            if side == 'attempt' and upc in orig_pcs: continue   # shared code both sides run: the original's row covers it
            k = (fname, '0x%X' % upc, side)
            ev = '%d runs, fill-sensitive %s, %d set aside, %s' % (n_, sens, sa, sha)
            old = rows.get(k)
            src_ = portstale.stamp_of(portstale.unit_of_function(fname) or unit) if side == 'attempt' else ''
            if old and old[4] not in ('', '?') and not old[4].endswith('(auto)'): rows[k] = [k[0], k[1], k[2], ev, old[4], old[5], src_]
            elif side == 'original' and sens == 'no':
                rows[k] = [k[0], k[1], k[2], ev, 'unused (auto)', 'the 0x00 and 0xFF stack fills give identical results', '']
            else:
                rows[k] = [k[0], k[1], k[2], ev, '?', 'attempt-only read: the C reads a local the original does not' if side == 'attempt'
                           else 'the value reaches a result: needs what the PS2 leaves there', src_]
    with open(p, 'w') as f:
        f.write(head)
        for k in sorted(rows): f.write('\t'.join(rows[k]).rstrip('\t') + '\n')

NO_OPAQUE_LIST = False
ARGSEED = None                                       # --argseed LOG: the port's PORT_ARGLOG lines (argseed.py)
def opaque_listed(fname):
    """config/port_opaque.tsv: library functions made opaque from the start for one function under test (FUNCTION, LIBADDR,
    reason): the library code is the same on both sides, so its result becomes an input and its call arguments are compared;
    used when a branch depends on library state the snapshot cannot reach (e.g. a finished file read)"""
    out = {}
    p = os.path.join(R, 'config/port_opaque.tsv')
    if os.path.exists(p):
        for l in open(p):
            c = l.rstrip('\n').split('\t')
            if len(c) >= 3 and not c[0].startswith('#') and c[0].lower() in (fname.lower(), '*'): out[int(c[1], 16)] = c[2]
    return out

def recomp_tree(src, root, ram):
    """for a file generated by scripts/recomp.py: root and the recompiled functions reachable from it in the original code"""
    head = open(src).read(600)
    m = re.search(r'Functions: ([0-9xA-Fa-f, ]+)', head)
    if 'scripts/recomp.py' not in head or not m: return [root]
    rec = {int(x, 16) for x in m.group(1).replace(',', ' ').split()}
    seen = set(); todo = [root]
    while todo:
        f = todo.pop()
        if f in seen: continue
        seen.add(f)
        for pc in range(f, func_end(f), 4):
            w = int.from_bytes(ram[pc:pc + 4], 'little')
            if w >> 26 == 3:
                t = (w & 0x3FFFFFF) << 2
                if t in rec: todo.append(t)
    return sorted(seen)

# ---- check -----------------------------------------------------------------------------------------------------------------
def vu_block(used, runs):
    """why a check that ran COP2 cannot be verified (the VU0 gate), or None"""
    if not used: return None
    if not ee.VU0_VALIDATED: return 'VU0 model not validated yet'
    unval = sorted(k for k in runs if k not in ee.VU0_VALIDATED_RULES)
    return 'depends on unvalidated VU0 rule %s' % ', '.join(unval) if unval else None

def vu_edge_text(runs):
    """'name N runs [tag]' for each VU0 edge case met (ee.VU_EDGE)"""
    return ', '.join('%s %d runs [%s]' % (k, n, ee.VU_EDGE[k][0]) for k, n in sorted(runs.items()))

def check(unit, runs, base, seed, record, verbose, src=None, min_runs=None):
    src = src or os.path.join(R, 'nonmatching', unit + '.c')
    if not os.path.exists(src): die('no attempt %s' % src)
    obj = os.path.join(OUT, 'obj', '%s_%s.o' % (unit, os.path.splitext(os.path.basename(src))[0])); compile_cw(src, obj)   # one object per source: parallel checks
    bases = base if isinstance(base, list) else [base]
    machs = []                                           # one machine per base image (--base given more than once): inputs
    for b_ in bases:                                     # carry their image's index; coverage and the opaque lists are shared
        ram_b, spr_b = base_image(b_); ext_b = bytearray(EXT_SIZE)
        funcs, info_b = link(obj, ext_b, image=ram_b)
        machs.append(Machine(ram_b, spr_b, ext_b))
        if len(machs) == 1: info = info_b
    clock_input = not ('scripts/recomp.py' in open(src).read(600) or os.path.abspath(src).startswith(os.path.join(R, 'port/sdk/pure') + os.sep))
    for m_ in machs: m_.clock_input = clock_input        # attempt-vs-original: timer and COP0 Count reads in game code are inputs
    mach = machs[0]; ram0 = mach.m.ram
    fmap = {sym_addr(f): v for f, v in funcs.items() if sym_addr(f) is not None}   # pointers to the unit's own functions
    for n, a, z in info['bound']: print('  %s: bound to the original at 0x%X (%d bytes)' % (n, a, z))
    for lo_, hi_ in info['shadow']: print('  a relocated table of the original at 0x%X-0x%X: private copy, never mutated' % (lo_, hi_))
    for n, w, z in info['private']:
        print('  %s (%d bytes, %s): not found in the original image: a private copy%s' % (n, z, 'writable' if w else 'read-only',
              ' (statics the original keeps elsewhere: differences there are real or need a name)' if w else ''))
    nw_ = [r_ for r_ in neverwritten.cached()[0] if r_[1] <= RODATA[0] or r_[0] >= RODATA[1]] if not os.environ.get('MIPSDIFF_MUTATE_ALL') else []
    print('  data no instruction can write (scripts/mipsdiff/neverwritten.py): %d ranges, %d bytes outside .rodata, never mutated'
          % (len(nw_), sum(h_ - l_ for l_, h_ in nw_)))
    shadow = info['shadow'] + [RODATA] + nw_      # never mutated (2026-12-26: data the game never writes, not only .rodata)
    import bisect as _bs
    _sh = []
    for l_, h_ in sorted(shadow):                  # merged, disjoint
        if _sh and l_ <= _sh[-1][1]: _sh[-1][1] = max(_sh[-1][1], h_)
        else: _sh.append([l_, h_])
    _shl = [l_ for l_, _ in _sh]
    def in_shadow(x):
        i_ = _bs.bisect_right(_shl, x) - 1
        return i_ >= 0 and x < _sh[i_][1]
    rnd = random.Random(seed)
    total_ok = True; summary = []; uninit_all = []; vu_by_fn = {}; vri_by_fn = {}   # vri: verified on validated-rule inputs (VU0 gate)
    ctext = open(src).read()
    asm_only = set(re.findall(r'INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\)', ctext))
    cdefs = set(re.findall(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{]*\)\s*\{', re.sub(r'INCLUDE_ASM\([^)]*\);', '', ctext), re.M))
    for fname, apc in sorted(funcs.items()):
        opc = sym_addr(fname)
        if opc is None or not (CODE_LO <= opc < CODE_HI): continue
        if fname in asm_only or (fname not in cdefs and not src.endswith('recomp.c')):
            # the original's own instructions (INCLUDE_ASM, or a local label inside one): nothing to compare
            print('%s: %s, the original instructions: not compared' % (fname, 'INCLUDE_ASM' if fname in asm_only else 'a label inside INCLUDE_ASM')); continue
        rtype, params = signature(src, fname) or ('i', ['i'] * 4)
        lo, hi = opc, func_end(opc)
        tree = recomp_tree(src, opc, ram0)               # a recompiled function: its recompiled callees count too
        brs = {}; dic = set()
        for t in tree:
            brs.update(branches(ram0, t, func_end(t))); dic |= set(constants(ram0, t, func_end(t)))
        dic = sorted(dic)
        if len(tree) > 1:
            lo, hi = min(tree), max(func_end(t) for t in tree)
            print('  recompiled call tree: %s' % ' '.join('0x%X' % t for t in sorted(tree)))
        cand = argseed.by_position(params, callsite_args(ram0, opc, sum(1 for p_ in params if p_ != 'f')))   # by parameter position
        snap = argseed.sample_callers(machs, opc, params, CODE_LO, CODE_HI, func_start, callsite_args, in_game)
        fkey = hashlib.sha1(('%s|%s|%s' % (opc, '|'.join(b_ or 'elf' for b_ in bases), params)).encode() + b''.join(open(b_, 'rb').read(1 << 16) for b_ in bases if b_)).hexdigest()[:16]   # None = the ELF's own image (no base.bin)
        fv, ft, fran = argseed.sample_frames(machs, opc, params, sym_addr('sys_updateFrame'),
                                             cache=os.path.join(OUT, 'argseed', '%s-%s.json' % (fname, fkey)))
        print('  snapshot frames: %s frames run per base, %d tuples' % ('/'.join(map(str, fran)), len(ft)))
        snap = ([snap[0][i] | fv[i] for i in range(len(params))], ft + [t for t in snap[1] if t not in ft], snap[2])
        seedl, fcases, sbases, srep = argseed.seeds(ram0, opc, lo, hi, params, CODE_LO, CODE_HI, func_start, callsite_args, fname, ARGSEED, snap=snap)
        for l_ in srep: print('  ' + l_)
        cand = [sorted(set(cand[i] if i < len(cand) else ()) | set(sbases[i])) for i in range(len(params))]
        fcases = {i: sorted(c, key=lambda c: (c[0], c[1] or 0, c[2])) for i, c in fcases.items() if c}
        seedq = collections.deque({'args': list(t), 'mem': {}, 'b': b_} for t in seedl for b_ in range(len(machs)))   # run first
        pre = argseed.presets(fname, R)                  # memory presets (config/mipsdiff_presets.tsv): each with the first seeds
        for pn, pm in pre:
            seedq.extend({'args': list(t), 'mem': dict(pm), 'b': b_} for t in seedl for b_ in range(len(machs)))
        if pre: print('  memory presets: %s (each with all %d argument seeds)' % (', '.join(pn for pn, _ in pre), len(seedl)))
        # inputs that gave a difference in an earlier check of this function (build/mipsdiff/diffs/NAME.jsonl) run first, on their
        # base (on every base for rows saved before 2026-12-26, which did not record it): a recheck that stops early would
        # otherwise never meet them again
        dpath = os.path.join(OUT, 'diffs', '%s.jsonl' % fname); old_d = []
        if os.path.exists(dpath):
            for l_ in open(dpath):
                try: j_ = json.loads(l_)
                except ValueError: continue
                mm = {}
                for k_, v_ in j_.get('mem', {}).items():
                    if k_.isdigit(): mm[int(k_)] = v_
                    elif k_ == 'rets': mm[k_] = tuple(v_)
                    elif k_ == 'io': mm[k_] = {int(a_): list(x_) for a_, x_ in v_.items()}
                    else: mm[k_] = v_
                for b_ in ([j_['b']] if 'b' in j_ and j_['b'] < len(machs) else range(len(machs))):
                    old_d.append({'args': list(j_['args']), 'mem': mm, 'b': b_})
            seedq.extendleft(reversed(old_d))
            print('  earlier differences replayed first: %d inputs (%s)' % (len(old_d), os.path.relpath(dpath, R)))
        lm_ = library_map(tree); op_, oh_, ol_ = {}, {}, {}
        for m_ in machs: m_.libmap = lm_; m_.opaque = op_; m_.opaque_hw = oh_; m_.opaque_listed = ol_
        mach = machs[0]
        uninit_sites = {}                                # (side, pc) -> [runs, set-aside differences, inputs (up to 10, original side)]
        for f0, why in ({} if NO_OPAQUE_LIST else opaque_listed(fname)).items():
            nm = next((n for n, v in symbols().items() if v == f0), 'FUN_%08x' % f0)
            mach.opaque[f0] = opaque_model(f0, nm); mach.opaque_listed[f0] = nm
            if fmap.get(f0, f0) != f0: mach.opaque[fmap[f0]] = mach.opaque[f0]
            print('  opaque library function: %s (0x%X; listed: %s)' % (nm, f0, why))
        print('%s (0x%X, %d bytes; attempt at 0x%X): %d conditional branches, %d parameters %s, returns %s; %d call sites seen'
              % (fname, opc, hi - lo, apc, len(brs), len(params), ''.join(params) or '-', rtype, max([len(c) for c in cand] or [0])))
        cover = {}; corpus = []; diffs = []; outcomes = {}; used = set(); stats = {}; hints = collections.deque(); chints = []; hinted = set();   # own-function hints (FIFO, first), callee hints
        just0 = unreachable()
        fn_reads = set()                                   # bytes the function's own instructions read (all runs)
        all_reads = set()                                  # bytes read anywhere in the call, callees included
        ints = [i for i, p in enumerate(params) if p != 'f']; flts = [i for i, p in enumerate(params) if p == 'f']
        over = sorted(ints[8:] + flts[8:])               # stack arguments (before 2026-12-25 never written: they read the stack's old bytes)
        if over: print('  stack arguments: %d (parameters %s)' % (len(over), ', '.join(str(i + 1) for i in over)))
        def val(p, i):
            c = cand[i] if i < len(cand) else []
            if p == 'f': return fbits(rnd.choice(FLOATS)) if rnd.random() < .6 else fbits(rnd.uniform(-1000, 1000))
            r = rnd.random()
            if c and r < .6: return rnd.choice(c)
            if r < .8: return rnd.choice(dic or INTERESTING) & M32
            return rnd.choice(INTERESTING) & M32 if p == 'i' else 0
        def rets(): return tuple(rnd.choice((0, 0, 1, -1, 2, 3, 0x7FFFFFFF)) for _ in range(rnd.randrange(1, 9)))
        def fresh():
            m_ = {} if rnd.random() < .7 else {'poll': rnd.getrandbits(32)}
            if mach.opaque: m_['rets'] = rets()
            return {'args': [val(p, i) for i, p in enumerate(params)], 'mem': m_, 'b': rnd.randrange(len(machs))}
        def mutate(inp):
            n = {'args': list(inp['args']), 'mem': dict(inp['mem']), 'b': inp.get('b', 0) if rnd.random() < .9 else rnd.randrange(len(machs))}
            # EE registers / VU memory / GS privileged (0x10000000..0x13FFFFFF, any segment) are no memory to mutate: their reads are the
            # MMIO inputs ('io' above); a byte mutation there raised ee.Hardware out of the check (0x312CB0 read 0x10000011, 2026-12-26)
            hw = lambda x: 0x10000000 <= (x & 0x1FFFFFFF) < 0x14000000
            fr = sorted(x for x in fn_reads if not (CODE_LO <= x < CODE_HI) and not (STACK_SP - STACK_WINDOW <= x < STACK_SP + 0x400) and not in_shadow(x) and not hw(x)); ar = sorted(x for x in all_reads if not in_shadow(x) and not hw(x))
            if rnd.random() < .05: n['mem']['poll'] = rnd.getrandbits(32)
            if mach.opaque and rnd.random() < .15: n['mem']['rets'] = rets()
            if mmio_rd and rnd.random() < .2:                # EE register reads: a sequence of values, then the base (0: idle)
                io = {a_: list(v_) for a_, v_ in n['mem'].get('io', {}).items()}
                a_ = rnd.choice(sorted(mmio_rd))
                io[a_] = [rnd.choice((0, 0x100, 0xFFFFFFFF, rnd.getrandbits(32)) + tuple(dic[:8])) for _ in range(rnd.randrange(1, 6))]
                n['mem']['io'] = io
            for _ in range(rnd.choice((1, 1, 2, 3))):
                if params and (not (fr or ar) or rnd.random() < .3):
                    i = rnd.randrange(len(params))
                    if i in fcases and rnd.random() < .5: n['args'][i] = argseed.apply_case(n['args'][i], rnd.choice(fcases[i]))   # one field
                    else: n['args'][i] = val(params[i], i)
                elif fr or ar:
                    a = rnd.choice(fr if fr and (not ar or rnd.random() < .6) else ar); r = rnd.random()
                    if r < .45: v = rnd.choice(dic or INTERESTING); width = rnd.choice((1, 2, 4))
                    elif r < .65: v = rnd.randrange(256); width = 1
                    elif r < .85: v = machs[n['b']].byte(a, n['mem']) ^ (1 << rnd.randrange(8)); width = 1
                    else: v = rnd.choice(INTERESTING); width = 4
                    a0 = a & ~(width - 1)
                    for k in range(width): n['mem'][a0 + k] = (v >> (8 * k)) & 255
            return n
        # early-stop floor: 1000 runs per conditional branch of the function, at least 500, at most 20000 (a function with
        # few branches runs one path; the inputs vary only the data through it)
        floor = min_runs if min_runs is not None else min(20000, max(500, 1000 * len(brs)))
        def add_hints(inp, clog):                       # comparison hints toward directions still uncovered
            seen_ = set()                                # one per (pc, address) per run (a loop compares once per iteration);
            for e_ in sorted(clog, key=lambda e: lo <= e[0] < hi):   # the function's own last: hints are taken newest first
                pc, addr, width, want = e_[:4]
                if (pc, addr) in seen_: continue
                seen_.add((pc, addr))
                c = cover.get(pc) or ccov.get(pc, [0, 0])
                if c[0] and c[1] or (CODE_LO <= addr < CODE_HI) or (STACK_SP - STACK_WINDOW <= addr < STACK_SP + 0x400) or in_shadow(addr): continue
                key = (pc, addr, want)
                if key in hinted: continue
                hinted.add(key)
                if len(e_) > 4: vals = [v - e_[5] for v in range(want + 1)] if 0 < want <= 64 else (want - e_[5],)   # switch cases
                else:
                    want = want if want < 1 << 63 else want - (1 << 64)
                    vals = (want, want + 1, want - 1) if want else (0, 1, -1, 0x80, -0x80)
                for v in vals:
                    n = {'args': list(inp['args']), 'mem': dict(inp['mem']), 'b': inp.get('b', 0)}
                    for q in range(width): n['mem'][addr + q] = (v >> (8 * q)) & 255
                    (hints if lo <= pc < hi else chints).append(n)
            while len(hints) > 20000: hints.popleft()
            del chints[:-2000]
        t0 = time.time(); ok_steps = []; ccov = {}; mmio_rd = set(); mmio_w = set(); mmio_n = 0
        vu_runs = {}; vu_used = 0                     # VU0: compared runs of the original that met each edge case; runs that ran COP2
        vcover = {}; excl = 0; excl_rules = {}         # coverage of the runs whose original met only validated VU0 rules; the others
        for m_ in machs: m_.m.ccover = ccov
        for k in range(runs):
            if k and k % PROGRESS_EVERY == 0:              # progress (iterations, not compared runs: skipped inputs count here)
                ndir = sum((cover.get(pc, [0, 0])[0] > 0) + (cover.get(pc, [0, 0])[1] > 0) for pc in brs)
                print('  progress: iteration %d, %d runs (%s), %d differences, directions %d/%d covered (+%d justified unreachable), corpus %d, %.0f s'
                      % (k, sum(outcomes.values()), ', '.join('%s %d' % kv for kv in sorted(outcomes.items())) or '-', len(diffs), ndir, 2 * len(brs),
                         sum(1 for pc in brs for t in (0, 1) if not cover.get(pc, [0, 0])[t] and (pc, t) in just0), len(corpus), time.time() - t0), flush=True)
            r_ = rnd.random()
            inp = (seedq.popleft() if seedq else hints.popleft() if hints and r_ < .5 else chints.pop() if chints and r_ < .65 else
                   fresh() if not corpus or rnd.random() < .1 else mutate(rnd.choice(corpus)))
            iargs = [inp['args'][i] for i in ints][:8]; fargs = [inp['args'][i] for i in flts][:8]; sargs = [inp['args'][i] for i in over]
            mach = machs[inp.get('b', 0)]
            cov = {}; rd = set() if k < 50 or k % 25 == 0 else None; clog = []
            try:
                # the original's step cap: 2M until 20 runs finished, then 20x the median finished run (at least 50000): runs where
                # the original does not finish are not inputs, and opaque library calls can leave a wait loop spinning
                cap = 2_000_000 if len(ok_steps) < 20 else min(2_000_000, max(50_000, 20 * sorted(ok_steps)[len(ok_steps) // 2]))
                a = mach.run(opc, iargs, fargs, inp['mem'], cover=(lo, hi, cov), fn_range=(lo, hi), fn_reads=fn_reads, reads=rd, cmplog=clog, max_steps=cap, stackargs=sargs)
                if a.status == 'timeout': b = a
                else:
                    b = mach.run(apc, iargs, fargs, inp['mem'], stackargs=sargs)
                    if a.status == 'ok' and len(ok_steps) < 1000: ok_steps.append(a.steps)
            except ee.Fault:                                # the input's own byte changes hit a bad address: not an input
                continue
            hw = next((r for r in (a, b) if r.status == 'hardware' and r.hwpc is not None and not (lo <= r.hwpc < hi)
                       and not (EXT_BASE <= r.hwpc < EXT_BASE + EXT_SIZE) and (clock_input or not is_clock(r.detail))), None)
                                                            # a library or game callee (shared code); in clock-input mode a library
                                                            # clock read too: its function's return values are then the clock input
            if hw is not None and genuine_hw(mach.m.ram, hw.hwpc, hw.detail, inp):
                                                            # a library callee does hardware I/O: opaque on both sides, run again
                f0 = hw.hwentry or func_start(hw.hwpc)       # where game code entered the library (the API boundary)
                if f0 not in mach.opaque:
                    nm = next((n for n, v in symbols().items() if v == f0), 'FUN_%08x' % f0)
                    mach.opaque[f0] = opaque_model(f0, nm); mach.opaque_hw[f0] = '%s (%s)' % (nm, hw.detail)
                    if fmap.get(f0, f0) != f0: mach.opaque[fmap[f0]] = mach.opaque[f0]   # the checked file's own copy of it
                                                    # (a sibling in a host file: 0x100DC0 calls its 0x1004E8) is the same boundary
                    print('  opaque %s function: %s (0x%X; %s)' % ('game' if in_game(f0) else 'library', nm, f0, hw.detail))
                    seedq.appendleft(inp)                   # run this input again with the callee opaque: a seed or preset
                    continue                                # tuple runs once, and was lost here (0x176DB0's presets, 2026-12-22)
            stop = [(r, who) for r, who in ((a, 'original'), (b, 'attempt')) if r.status in ('hardware', 'unsupported')]
            if stop and any(isinstance(x, int) for x in inp['mem']):
                outcomes['wild'] = outcomes.get('wild', 0) + 1  # reached only through mutated memory (a wild pointer): not an input
                continue
            for r, who in stop:
                print('  not verifiable here (%s): %s (%s)' % (who, r.status, r.detail)); return 3
            outcomes[a.status] = outcomes.get(a.status, 0) + 1
            if a.status == 'ok':
                vu_used += bool(a.vu_ops or b.vu_ops)
                for k_ in a.vu_edge: vu_runs[k_] = vu_runs.get(k_, 0) + 1
            if a.status in ('fault', 'timeout'):            # the original crashes or loops on this input (a wild pointer or a cycle
                if a.status == 'timeout' and clog: add_hints(inp, clog)   # (its comparisons still point at inputs worth trying)
                continue                                    # from the mutation, a null): not an input the game gives it; not compared
            if rd: all_reads |= {x for x in rd if not (CODE_LO <= x < CODE_HI) and not (STACK_SP - STACK_WINDOW <= x < STACK_SP + 0x400)}
            used |= a.models | b.models
            mmio_rd |= set(a.mmio_reads); mmio_w |= {e[0] for e in a.mmio}; mmio_n += len(a.mmio)
            d = differences(mach, a, b, rtype, inp['mem'], ((lo, hi), (min(funcs.values()), EXT_BASE + EXT_SIZE)), stats, fmap=fmap)
            for side, r_ in (('original', a), ('attempt', b)):
                if a.status == 'ok' and r_.uninit:
                    e_ = uninit_sites.setdefault((side, r_.uninit_pc), [0, 0, []]); e_[0] += 1
                    if side == 'original' and len(e_[2]) < 10: e_[2].append(inp)
                    if d: e_[1] += 1
            if d and a.status == 'ok' and (a.uninit or b.uninit):
                # a side read a stack byte nothing wrote (garbage: the two frames differ in layout): set aside, counted, the first shown
                outcomes['uninit-stack'] = outcomes.get('uninit-stack', 0) + 1
                if outcomes['uninit-stack'] == 1:
                    u = a if a.uninit else b
                    print('  difference after an uninitialised stack read (0x%X at pc 0x%X, %s), set aside: %s'
                          % (u.uninit, u.uninit_pc, 'original' if u is a else 'attempt', '; '.join(d)[:200]))
                d = []
            if d:
                diffs.append((inp, d))
                if len(diffs) <= 50:
                    os.makedirs(os.path.join(OUT, 'diffs'), exist_ok=True)
                    with open(os.path.join(OUT, 'diffs', '%s.jsonl' % fname), 'a' if len(diffs) > 1 else 'w') as f:
                        f.write(json.dumps({'run': k, 'args': inp['args'], 'b': inp.get('b', 0), 'mem': {str(x): v for x, v in inp['mem'].items()}, 'diff': d}) + '\n')
                if len(diffs) <= 5: print('  DIFFERENCE on run %d (args %s, %d bytes changed): %s' % (k, ' '.join('%X' % x for x in inp['args']), len(inp['mem']), '; '.join(d)))
            new = False
            for pc, c in cov.items():
                e = cover.setdefault(pc, [0, 0])
                for t in (0, 1):
                    if c[t] and not e[t]: new = True
                    e[t] += c[t]
            if new and a.status == 'ok': corpus.append(inp)
            inval = sorted(set(a.vu_edge) - set(ee.VU0_VALIDATED_RULES)) if a.status == 'ok' else []
            if inval:                                       # excluded from the validated-rule coverage (user, 2026-12-24)
                excl += 1
                for r_ in inval: excl_rules[r_] = excl_rules.get(r_, 0) + 1
            else:
                for pc, c in cov.items():
                    e = vcover.setdefault(pc, [0, 0]); e[0] += c[0]; e[1] += c[1]
            # stop at the first compared run at or past the floor with every direction covered or justified (was: only at k == floor
            # exactly, or on new coverage after it; a faulted or timed-out iteration `continue`s before this line, so a run whose
            # floor iteration faulted never stopped early: 0x312CB0 / 0x313590 ran to 200000, 2026-12-22)
            if (k >= floor and all(cover.get(pc, [0, 0])[t] or (pc, t) in just0 for pc in brs for t in (0, 1))
                    and (not excl or all(vcover.get(pc, [0, 0])[t] or (pc, t) in just0 for pc in brs for t in (0, 1)))): break
            if a.status == 'ok': add_hints(inp, clog)
            if verbose and k % 500 == 0: print('  run %d: %d/%d directions, corpus %d, %d bytes read, %.0fs' % (k, sum((cover.get(pc, [0, 0])[0] > 0) + (cover.get(pc, [0, 0])[1] > 0) for pc in brs), 2 * len(brs), len(corpus), len(fn_reads), time.time() - t0))
        just = unreachable()
        dirs = [(pc, t) for pc in sorted(brs) for t in (0, 1)]
        justified = [(pc, t) for pc, t in dirs if not cover.get(pc, [0, 0])[t] and (pc, t) in just]
        covered = sum(1 for pc, t in dirs if cover.get(pc, [0, 0])[t])
        need = len(dirs) - len(justified)
        pct = 100.0 * covered / need if need else 100.0
        missing = ['0x%X %s' % (pc, ('not taken', 'taken')[t]) for pc, t in dirs if not cover.get(pc, [0, 0])[t] and (pc, t) not in just]
        for pc, t in justified: print('  0x%X %s: not covered, justified unreachable: %s' % (pc, ('not taken', 'taken')[t], just[(pc, t)]))
        print('  %d runs in %.0f s (%s; a run where the original faults is not an input: not compared), %d differences; branch directions covered %d/%d (%.1f%%)%s'
              % (sum(outcomes.values()), time.time() - t0, ', '.join('%s %d' % kv for kv in sorted(outcomes.items())), len(diffs), covered, need, pct,
                 '; uncovered: ' + ', '.join(missing[:200]) + (' ...' if len(missing) > 200 else '') if missing else ''))
        if vu_used:
            print('  VU0 (COP2) used in %d runs; edge cases met by the original (compared runs; the verification depends on these rules): %s'
                  % (vu_used, vu_edge_text(vu_runs) or 'none'))
            vcov = sum(1 for pc, t in dirs if vcover.get(pc, [0, 0])[t])
            if vu_block(vu_used, vu_runs) and ee.VU0_VALIDATED and not diffs and vcov == need and outcomes.get('ok', 0) > excl:
                # the gate on validated-rule inputs (user, 2026-12-24): every direction covered by runs whose original stays within
                # VU0_VALIDATED_RULES; the runs that met another rule are compared but not counted, and listed in the row
                vri_by_fn[fname] = (excl, dict(excl_rules))
                print('  verified (validated-rule inputs): every direction covered by the %d runs within the validated VU0 rules; %d runs '
                      'excluded (%s), compared but not counted (method +vu0-%s+validated-inputs)'
                      % (outcomes.get('ok', 0) - excl, excl, ', '.join('%s %d' % kv for kv in sorted(excl_rules.items())), ee.VU0_VALIDATED))
            elif vu_block(vu_used, vu_runs):
                print('  %s: recorded as pending, not verified (validated-rule inputs cover %d/%d directions%s)'
                      % (vu_block(vu_used, vu_runs), vcov, need, '; %d differences' % len(diffs) if diffs else ''))
            else: print('  VU0 model validated against: %s (recorded in the row: method +vu0-%s)' % (ee.VU0_VALIDATED, ee.VU0_VALIDATED))
        vu_by_fn[fname] = (vu_used, vu_runs)
        usites = []
        for (side, upc), (n_, sa, ins) in sorted(uninit_sites.items()):
            sens = '-'
            if side == 'original' and ins:
                sens = 'no'
                for i_ in ins:                              # the same input with the stack window filled 0x00, then 0xFF
                    ia = [i_['args'][i] for i in ints][:8]; fa = [i_['args'][i] for i in flts][:8]; sk = [i_['args'][i] for i in over]
                    mach = machs[i_.get('b', 0)]
                    r0 = mach.run(opc, ia, fa, dict(i_['mem'], stackfill=0), stackargs=sk)
                    r1 = mach.run(opc, ia, fa, dict(i_['mem'], stackfill=0xFF), stackargs=sk)
                    if r0.status != r1.status or (r0.status == 'ok' and differences(mach, r0, r1, rtype, i_['mem'], ((lo, hi), (lo, hi)), {})):
                        sens = 'yes'; break
            usites.append((upc, side, n_, sens, sa))
            print('  uninitialised stack read at pc 0x%X (%s): %d runs, fill-sensitive %s, %d differences set aside' % (upc, side, n_, sens, sa))
        uninit_all.append((fname, usites))
        used |= {'opaque ' + v[0] for v in mach.opaque.values()}
        if used: print('  modelled library functions: ' + ', '.join(sorted(used)))
        if stats.get('codewords'): print('  %d words held a code address of the function on each side (a saved return address copied into data): equal' % stats['codewords'])
        if stats.get('funcptrs'): print('  %d words held a pointer to one of the unit\'s own functions on each side (original entry / attempt entry): equal' % stats['funcptrs'])
        ok = not diffs and covered == need and outcomes.get('ok', 0) > 0 and (not vu_block(vu_used, vu_runs) or fname in vri_by_fn)
        total_ok &= ok
        if mmio_w or mmio_rd:
            print('  EE registers (MMIO log): %d writes compared in order over all runs; written %s; read (inputs) %s'
                  % (mmio_n, ' '.join('0x%X' % x for x in sorted(mmio_w)) or '-', ' '.join(map(regname, sorted(mmio_rd))) or '-'))
        summary.append((fname, sum(outcomes.values()), covered, need, len(diffs), sorted(used), len(justified), ok,
                        sorted(mach.opaque_hw.values()), sorted(mach.opaque_listed.values()), usites, (sorted(mmio_w), sorted(mmio_rd), mmio_n)))
    if not summary: die('%s defines no function with a known original address' % unit, 3)
    is_recomp = 'scripts/recomp.py' in open(src).read(600)
    is_pure = os.path.abspath(src).startswith(os.path.join(R, 'port/sdk/pure') + os.sep)
    def is_gated(it): return vu_block(*vu_by_fn.get(it[0], (0, {}))) and not it[4] and it[2] == it[3] and it[0] not in vri_by_fn
    def record_gated(sha):                         # VU0 gate: clean host/recomp checks held back by vu_block() wait as pending rows
        gated = [it for it in summary if is_gated(it)]
        if gated:          # the VU0 gate: clean checks of COP2-using functions wait as pending rows
            import fcntl
            lockf = open(os.path.join(OUT, 'record.lock'), 'w'); fcntl.flock(lockf, fcntl.LOCK_EX)
            vp_ = os.path.join(R, 'config/port_verified.tsv'); gk = {('recomp:' if is_recomp else 'host:') + it[0] for it in gated}
            if os.path.exists(vp_):
                old_ = open(vp_).read().splitlines(True)
                open(vp_, 'w').write(''.join(l for l in old_ if l.startswith('#') or l.split('\t', 1)[0] not in gk))
            for it in gated:
                key = ('recomp:' if is_recomp else 'host:') + it[0]
                portstale.record_pending(key, sha, '%s: %d runs, 0 differences, %d/%d directions; %s (edge cases: %s)'
                                         % (it[0], it[1], it[2], it[3], vu_block(*vu_by_fn[it[0]]), vu_edge_text(vu_by_fn[it[0]][1]) or 'none'))
            portstale.save_recipe([('recomp:' if is_recomp else 'host:') + it[0] for it in gated], RECIPE_ARGS)
            fcntl.flock(lockf, fcntl.LOCK_UN); lockf.close()
            print('recorded as pending in config/port_pending.tsv (VU0 gate): ' + ', '.join(it[0] for it in gated))
    def left_of(items):
        return '; '.join('%s: %d runs, %d differences, %d/%d directions (%.1f%%)%s' % (it[0], it[1], it[4], it[2], it[3], 100.0 * it[2] / it[3] if it[3] else 100,
                         '; ' + vu_block(*vu_by_fn[it[0]]) if vu_block(*vu_by_fn.get(it[0], (0, {}))) else '') for it in items)
    def demote(keys, sha):
        """keys checked and NOT verified: a verified row from an earlier check no longer stands (2026-12-26: a failing recheck
        used to leave it in place); each gets a pending row with this run's result (caller holds record.lock)"""
        vp_ = os.path.join(R, 'config/port_verified.tsv')
        if os.path.exists(vp_):
            ks = {k for k, _ in keys}; old_ = open(vp_).read().splitlines(True)
            gone = [l.split('\t', 1)[0] for l in old_ if not l.startswith('#') and l.split('\t', 1)[0] in ks]
            if gone:
                open(vp_, 'w').write(''.join(l for l in old_ if l.startswith('#') or l.split('\t', 1)[0] not in ks))
                print('  verified row withdrawn (this check did not verify it): ' + ', '.join(gone))
        for k, items in keys: portstale.record_pending(k, sha, left_of(items))
        portstale.save_recipe([k for k, _ in keys], RECIPE_ARGS)
    pfx = 'recomp:' if is_recomp else 'host:' if is_pure else None
    if record and (total_ok or is_recomp or is_pure) and any(it[7] for it in summary):
        sha = '+'.join(hashlib.sha1(open(b_, 'rb').read()).hexdigest()[:12] if b_ else 'elf' for b_ in bases)
        vp = os.path.join(R, 'config/port_verified.tsv')
        rows_ = []
        def row(name, method, items):
            hw = sorted({h for it in items for h in it[8]}); hwck = [h for h in hw if is_clock(h)]; hw = [h for h in hw if h not in hwck]; listed = sorted({h for it in items for h in it[9]})
            ns = sum(len(it[10]) for it in items)
            mw = sorted({x for it in items for x in it[11][0]}); mr = sorted({x for it in items for x in it[11][1]})
            if mw or mr: method += '+mmio-log'
            ck = [x for x in mr if is_clock_key(x)]
            if ck or hwck: method += '+clock-input'
            if hw: method += '+opaque-hw'
            if listed: method += '+opaque-listed'
            notes = '; '.join('%s: %d runs, %d/%d (%.0f%%)%s%s' % (it[0], it[1], it[2], it[3], 100.0 * it[2] / it[3] if it[3] else 100,
                    ', %d justified unreachable' % it[6] if it[6] else '', ', models ' + '+'.join(it[5]) if it[5] else '') for it in items)
            if hw: notes += '; fnstat pending: hardware behind opaque library calls ' + ', '.join(hw)
            if listed: notes += '; opaque by config/port_opaque.tsv: ' + ', '.join(listed)
            if ns: notes += '; %d uninitialised stack read sites (config/port_uninit.tsv)' % ns
            vt = '; '.join('%s: %s' % (it[0], vu_edge_text(vu_by_fn[it[0]][1]) or 'none') for it in items if vu_by_fn.get(it[0], (0,))[0])
            if vt: method += '+vu0-%s' % ee.VU0_VALIDATED; notes += '; VU0 model validated against %s; edge cases met (rules they depend on, docs/PORT.md VU0 macro mode): %s' % (ee.VU0_VALIDATED, vt)
            vri = [(it[0], vri_by_fn[it[0]]) for it in items if it[0] in vri_by_fn]
            if vri:
                method += '+validated-inputs'
                notes += '; verified (validated-rule inputs): ' + '; '.join('%s: %d runs excluded, excluded rules: %s' % (
                    f_, n_, ','.join('%s=%d' % kv for kv in sorted(rr.items()))) for f_, (n_, rr) in vri)
            if ck: notes += '; clock inputs (per-read value sequences, varied): ' + ' '.join(map(regname, ck))
            if hwck: notes += '; clock inputs (opaque library clock functions, return values varied): ' + ', '.join(hwck)
            if mw or mr: notes += ('; MMIO log: %d register writes compared in order, written %s, read as inputs %s'
                                   % (sum(it[11][2] for it in items), ' '.join('0x%X' % x for x in mw) or '-', ' '.join(map(regname, mr)) or '-'))
            rows_.append((name, '%s\t%s\t%s\t%s\t%s\t%s\n' % (name, method, time.strftime('%Y-%m-%d'), sha, portstale.stamp_of(name), notes)))
        if is_recomp:
            for it in summary:
                if it[7]: row('recomp:' + it[0], 'mipsdiff-recomp', [it])
        elif is_pure:
            for it in summary:
                if it[7]: row('host:' + it[0], 'mipsdiff-host', [it])
        else: row(unit, 'mipsdiff', summary)
        import fcntl
        lockf = open(os.path.join(OUT, 'record.lock'), 'w'); fcntl.flock(lockf, fcntl.LOCK_EX)   # parallel checks: one writer at a time
        names_ = {n for n, _ in rows_}
        old = open(vp).read().splitlines(True) if os.path.exists(vp) else []
        keep = [portstale.V_HEAD] + [l for l in old if not l.startswith('#') and l.split('\t', 1)[0] not in names_]
        open(vp, 'w').write(''.join(keep + [r for _, r in rows_]))
        record_uninit(unit, uninit_all, sha)
        for n in names_: portstale.drop_pending(n)
        if pfx: demote([(pfx + it[0], [it]) for it in summary if not it[7] and not is_gated(it)], sha)
        fcntl.flock(lockf, fcntl.LOCK_UN); lockf.close()
        portstale.save_recipe(names_, RECIPE_ARGS)
        print('recorded in config/port_verified.tsv')
        if is_recomp or is_pure: record_gated(sha)
    elif record and not total_ok and not (is_recomp or is_pure):    # checked, not verified: what is left, with the source hash
        sha = '+'.join(hashlib.sha1(open(b_, 'rb').read()).hexdigest()[:12] if b_ else 'elf' for b_ in bases)
        import fcntl
        lockf = open(os.path.join(OUT, 'record.lock'), 'w'); fcntl.flock(lockf, fcntl.LOCK_EX)
        demote([(unit, summary)], sha)
        record_uninit(unit, uninit_all, sha)          # uninitialised reads are recorded on every recorded run, verified or not
        fcntl.flock(lockf, fcntl.LOCK_UN); lockf.close()
        print('recorded as pending in config/port_pending.tsv' + (' (uninitialised reads in config/port_uninit.tsv)' if any(x for _, x in uninit_all) else ''))
    elif record:                                       # no recompiled/host function verified: pending rows, and their uninitialised reads
        sha = '+'.join(hashlib.sha1(open(b_, 'rb').read()).hexdigest()[:12] if b_ else 'elf' for b_ in bases)
        record_gated(sha)
        if pfx:
            import fcntl
            lockf = open(os.path.join(OUT, 'record.lock'), 'w'); fcntl.flock(lockf, fcntl.LOCK_EX)
            demote([(pfx + it[0], [it]) for it in summary if not it[7] and not is_gated(it)], sha)
            fcntl.flock(lockf, fcntl.LOCK_UN); lockf.close()
        record_uninit(unit, uninit_all, sha)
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
    bad = 0; vu_expected = 0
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
        clamp = sorted(set(m.vu_edge) & {'exp255_in', 'exp255_out', 'overflow'})
        expected = not ok and bool(clamp)              # PCSX2 clamps exponent 255 to 0x7F7FFFFF, ee.py does not (docs/PORT.md VU0)
        bad += not ok and not expected; vu_expected += expected
        print('%-28s %s  %s: wrote %d bytes, %d differ from PCSX2; returns %s %s; PCSX2 also changed %d bytes outside the call (background)'
              % (name, os.path.basename(dp), 'MATCH' if ok else 'DIFFERENT', len(wrote), len(wrong), rt,
                 ('0x%X' % (v0 if rt == 'i' else f0)) + ('' if not retbad else ' (PCSX2 0x%X)' % ((c['v0'] if rt == 'i' else c['f0']) & M32)), len(missed)))
        if m.vu_ops: print('    VU0: %d COP2 instructions; edge cases met: %s%s' % (m.vu_ops, ', '.join('%s %d [%s]' % (k, n_, ee.VU_EDGE[k][0])
                                for k, n_ in sorted(m.vu_edge.items())) or 'none', '; difference EXPECTED (PCSX2 clamps exponent 255: %s), not counted' % ', '.join(clamp) if expected else ''))
        for i in wrong[:5]:
            a = 0x100000 + i if i < 0x1F00000 else SPR_BASE + i - 0x1F00000
            print('    0x%08X: interpreter %02X, PCSX2 %02X (before %02X)' % (a, img[i], after[i], before[i]))
    print('%d captures, %d bad%s' % (len(caps), bad, ', %d with the expected exponent-255 difference' % vu_expected if vu_expected else ''))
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
        fmap = {sym_addr(f): v for f, v in funcs.items() if sym_addr(f) is not None}   # pointers to the unit's own functions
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
                d = differences(Machine(bytearray(ram0), bytearray(spr0), ext0), a, b, sig[0], {}, fmap=fmap)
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
        global RECIPE_ARGS
        RECIPE_ARGS = [os.path.relpath(x, R) if os.path.exists(x) and os.path.isabs(x) else x for x in a if x not in ('--record', '-v')]
        base = []
        while '--base' in a: base.append(opt('--base'))
        runs = int(opt('--runs', '200000')); seed = int(opt('--seed', '1'))
        rec = flag('--record'); v = flag('-v'); alt = opt('--src'); global NO_OPAQUE_LIST, ARGSEED; NO_OPAQUE_LIST = flag('--no-opaque-list'); ARGSEED = opt('--argseed', None)
        if alt and rec and 'scripts/recomp.py' not in open(alt).read(600) and not os.path.abspath(alt).startswith(os.path.join(R, 'port/sdk/pure') + os.sep):
            die('--record: nonmatching/UNIT.c, port/sdk/pure/*.c or a file generated by scripts/recomp.py')
        if not base: base = [os.path.join(OUT, 'base.bin')] if os.path.exists(os.path.join(OUT, 'base.bin')) else [None]
        if len(a) != 1: die(__doc__)
        sys.exit(check(a[0], runs, base, seed, rec, v, alt))
    if cmd == 'recheck':
        dry = flag('--dry-run'); keys = list(a)
        if '--stale' in keys:
            keys = [k for k in keys if k != '--stale'] + [u for t, u, x, st, d in portstale.report() if st in ('STALE', 'NOHASH', 're-check') and t in ('port_verified', 'port_pending')]
        if not keys: die(__doc__)
        rc = 0; rcp = portstale.recipes(); rows = {c[0]: c for c in portstale._rows(portstale.VERIFIED)}
        rows.update({c[0]: [c[0], '', c[1], c[2], c[3]] for c in portstale._rows(portstale.PENDING) if c[0] not in rows})
        for k in dict.fromkeys(keys):
            if k in rcp: args = rcp[k].split()
            else:   # before recipes: the bases by their recorded sha1, the unit (or host --src FILE) from the row
                c = rows.get(k)
                if not c: print('%s: no recipe and no row' % k); rc = 1; continue
                want = c[3].split('+'); found = {}
                for f in glob.glob(os.path.join(OUT, '**', '*.bin'), recursive=True):
                    if len(found) == len(want): break
                    h = hashlib.sha1(open(f, 'rb').read()).hexdigest()[:12]
                    if h in want and h not in found: found[h] = os.path.relpath(f, R)
                if any(h not in found for h in want if h != 'elf'): print('%s: no recipe; base image(s) %s not found under build/mipsdiff/' % (k, ' '.join(h for h in want if h not in found))); rc = 1; continue
                src = c[4].split('@')[0]
                head = ['host', '--src', src] if k.startswith('host:') else [k] if not k.startswith('recomp:') else None
                if head is None: print('%s: no recipe (recompiled stopgap: run its check by hand)' % k); rc = 1; continue
                args = head + sum((['--base', found[h]] for h in want if h != 'elf'), [])
                print('%s: no recipe recorded: bases found by hash, default budget; an --argseed file or --runs the first check needed is not known' % k)
            need = [args[i + 1] for i in range(len(args) - 1) if args[i] in ('--base', '--argseed', '--src')]
            gone = [x for x in need if not os.path.exists(os.path.join(R, x))]
            if gone:   # memory images are local (build/, never in git): say which ones this checkout lacks instead of running without them
                print('%s: NOT RUN: the recipe needs %s, not present in this checkout (%s)' % (k, ', '.join(gone), 'memory images are local, under build/mipsdiff/ of the checkout that took them; copy them here or re-run there' if any(g.endswith(('.bin', '.raw')) for g in gone) else 'restore the file'))
                rc = 1; continue
            cmdl = [sys.executable, '-I', '-u', os.path.abspath(__file__), 'check'] + args + ['--record']
            print('%s: %s' % (k, ' '.join(['scripts/mipsdiff/mipsdiff.py', 'check'] + args + ['--record'])))
            if not dry: rc |= subprocess.run(cmdl, cwd=R).returncode
        sys.exit(rc)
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
        if os.path.dirname(a[0]): os.makedirs(os.path.dirname(a[0]), exist_ok=True)
        open(a[0], 'wb').write(imgs[0])
        print('wrote %s (%d bytes, sha1 %s)' % (a[0], len(imgs[0]), hashlib.sha1(imgs[0]).hexdigest()))
        sys.exit(0)
    die(__doc__)

if __name__ == '__main__':
    main()
