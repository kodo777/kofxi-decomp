"""Data of the original that no instruction of the executable can write: mipsdiff never mutates it (an input the game cannot give).

A static scan of every function of the executable (game and library code, build/labels.json), on the ELF image:
- forward propagation per function over its control flow: a register holds a set of possible data addresses, made by lui (an
  upper half: 'hi') and addiu/ori on it, copied by move (addu/or/daddu with $zero), joined by union; any other write and a call
  (caller-saved registers) clear it, and at the entry it holds none: every way an address gets into a register is followed (a
  register, a store, which escapes, or a pointer table of the image, which escapes);
- a store whose base register holds a constant address writes those bytes; a word, doubleword or quadword spill to the
  function's frame ($sp + offset) and its reload carry the value (the frame is not addressed otherwise for such a slot: a
  pointer to a local that aliased a spill slot holding a data address is not modelled);
- an address escapes when a register holding it is used in any other way than as the base of a load or store or in addiu/ori/move:
  stored as a value, passed in a0-t3 at a call, returned in v0/v1, used in arithmetic (an index added), compared, jumped to;
  a set of possible addresses that grows past CAP (a pointer stepped in a loop) becomes indexed addresses ('xa'), one from the
  lowest address of each 64 KB cluster of them (at most CAP clusters), else escapes;
- a word of the data or .rodata image that holds an address in the data region (a pointer table) makes that address escape.
An escaped address makes its object writable: from that address up to the next symbol (config/symbol_addrs.txt,
build/labels.json, config/mipsdiff_dataobjs.tsv: reviewed object starts in library data) or the next escaped address, whichever comes first. Library data has no symbols, so the escaped addresses
are its object starts; the bound assumes a pointer is not stepped backwards or past the next object that has its own escaped
address (a heuristic bound, not a proof). An index added to an address (addu: 'xa') stays in that address's object: a store through it or any
escape makes the object writable. An index added to an upper half ('xh': lui, addu, then the low half as the access's offset)
belongs to the object at upper + offset: a store through it makes that object writable (an addiu on it makes it 'xa'); any other
use of it makes the whole 64 KB window around it writable. An upper half used as a value (passed, stored) is the address
upper << 16 itself.
Everything else in the region is never written: the game reads it only through constant addresses.

Not modelled, each on the writable side or outside the region: DMA from the IOP writes only into buffers whose address the EE
passed (escaped); no EE code sets $gp (no lui/addiu of it in the code range), so its accesses (counted: words of data blobs
inside the code range decoded as instructions) have an unknown base. Such blobs decoded as code can only add writes and escapes.
Usage: python3 -I scripts/mipsdiff/neverwritten.py [--reads FUNC_ADDR]   (summary, or the constant-address loads of one function)"""
import bisect, hashlib, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CODE_LO, CODE_HI = 0x100000, 0x358400
REGION = (0x358400, 0x1DFBF80)          # .data, .rodata and .bss of the image (config/splat.yaml)
CAP = 8
CALL_KILL = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 31]
LOADS = {32: 1, 33: 2, 35: 4, 36: 1, 37: 2, 39: 4, 55: 8, 26: 8, 27: 8, 34: 4, 38: 4, 30: 16, 49: 4, 53: 8, 54: 16}   # lb..ld, lq, lwc1, ldc1, lqc2
STORES = {40: 1, 41: 2, 43: 4, 63: 8, 44: 8, 45: 8, 42: 4, 46: 4, 31: 16, 57: 4, 61: 8, 62: 16}   # sb..sd, sq, swc1, sdc1, sqc2

def in_region(a): return REGION[0] <= a < REGION[1]

def _image():
    b = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
    return b, (lambda a: int.from_bytes(b[0x100 + a - 0x100000:0x104 + a - 0x100000], 'little'))

def _labels():
    L = sorted(int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json'))))
    S = set(L)
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'\s*[A-Za-z_.$][\w.$]*\s*=\s*(0x[0-9A-Fa-f]+)\s*;', l)
        if m: S.add(int(m.group(1), 16))
    for l in open(os.path.join(R, 'config/mipsdiff_dataobjs.tsv')):   # object starts the symbols do not give (library data)
        if l.startswith('0x'): S.add(int(l.split('\t')[0], 16))
    return L, sorted(S)

_jt = None
def _jtargets(wd):
    """code addresses held by words of the data image (jump tables, code pointers), sorted"""
    global _jt
    if _jt is None:
        _jt = sorted({v for v in (wd(a) for a in range(0x358400, 0x405700, 4)) if CODE_LO <= v < CODE_HI and v & 3 == 0})
    return _jt

def _succ(f, end, wd):
    succ = {pc: ([pc + 4] if pc + 4 < end else []) for pc in range(f, end, 4)}
    calls = set()
    for pc in range(f, end, 4):
        w = wd(pc); op = w >> 26; fn = w & 63; ds = pc + 4
        if ds >= end: continue
        tgt = pc + 4 + (((w & 0xFFFF) ^ 0x8000) - 0x8000) * 4
        likely = op in (20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (2, 3, 18, 19))
        if op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) in (0, 1, 2, 3, 16, 17, 18, 19)):
            tl = [tgt] if f <= tgt < end else []
            if likely: succ[pc] = [ds] + ([pc + 8] if pc + 8 < end else []); succ[ds] = tl
            else: succ[ds] = tl + ([pc + 8] if pc + 8 < end else [])
        elif op == 2:
            t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
            succ[ds] = [t] if f <= t < end else []
        elif op == 3 or (op == 0 and fn == 9):
            calls.add(ds); succ[ds] = [pc + 8] if pc + 8 < end else []
        elif op == 0 and fn == 8:
            if ((w >> 21) & 31) == 31: succ[ds] = []
            else:                                        # a jump table: the function's addresses that words of the data hold
                jt = _jtargets(wd); i = bisect.bisect_left(jt, f); t = []
                while i < len(jt) and jt[i] < end: t.append(jt[i]); i += 1
                succ[ds] = t or list(range(f, end, 4))
    return succ, calls

class _Ram:
    def __init__(self, b): self.ram = bytearray(0x100000) + bytearray(b[0x100:0x100 + 0x305700])
_md = _ram = None
def _callee_args(pc, wd):
    """the argument registers a call's target reads (mipsdiff.arity: backward liveness over the callee); a jalr: all of a0-t3"""
    global _md, _ram
    w = wd(pc - 4)
    if w >> 26 != 3: return [4, 5, 6, 7, 8, 9, 10, 11]
    t = (pc & 0xF0000000) | (w & 0x3FFFFFF) << 2
    if not CODE_LO <= t < CODE_HI: return [4, 5, 6, 7, 8, 9, 10, 11]
    if _md is None:
        import mipsdiff as _m; _md = _m; _ram = _Ram(open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read())
    try: return _md.arity(t, _ram)
    except Exception: return [4, 5, 6, 7, 8, 9, 10, 11]

def _widen(vals, esc):
    """a set of addresses past CAP (a pointer stepped through a table): base + an unknown index from the lowest address of each
    cluster of exact or indexed addresses within 64 KB (a register that held a stepped pointer into one table on one path and into
    another table on another: 0x13B010's t1, g_35dc90 then g_sides, 2026-12-26); more than CAP clusters, or an upper half, escape"""
    if all(k in ('a', 'xa') for k, _ in vals):
        cl = []
        for a in sorted(a for _, a in vals):
            if not cl or a - cl[-1] >= 0x10000: cl.append(a)
        if len(cl) <= CAP: return frozenset(('xa', lo) for lo in cl)
    esc(vals); return frozenset()

def scan_function(f, end, wd, out):
    """out: dict with 'written' (set of (lo, hi)), 'escaped' (set of addresses), 'hiesc' (set of upper halves), 'reads' {f: [(a, n)]},
    'gpstore' count"""
    succ, calls = _succ(f, end, wd)
    st = {f: {}}                                     # pc -> {reg: frozenset of ('a', addr) / ('h', hi)}; absent: unknown
    work = [f]; reads = out['reads'].setdefault(f, set())
    def esc(vals):
        for k, v in vals:
            if k in ('a', 'xa', 'h'): out['escaped'].add(v)   # an upper half used as a value is the address hi << 16 itself
            else:
                out['hiesc'].add(v & 0xFFFF0000)
                if 'dbg' in out: out['dbg'].setdefault(v & 0xFFFF0000, []).append(pc)
    seen_esc = {}
    while work:
        pc = work.pop()
        s = dict(st[pc]); w = wd(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; rd = (w >> 11) & 31; fn = w & 63
        imm = ((w & 0xFFFF) ^ 0x8000) - 0x8000
        def get(r): return s.get(r) if r else None
        def use_escape(*regs):
            for r in regs:
                v = get(r)
                if v: esc(v)
        def addr_of(base):                           # exact addresses; an indexed base ('x') writes into its object
            v = get(base)
            if not v: return []
            return [a + imm for k, a in v if k in ('a', 'h')]
        def indexed(base): return [(a + (imm if k == 'xh' else 0)) & 0xFFFFFFFF for k, a in (get(base) or ()) if k in ('xa', 'xh')]
        new = None; writes = None
        if op == 15: writes = rt; new = frozenset([('h', (w & 0xFFFF) << 16)])
        elif op in (9, 25) or op == 13:              # addiu/daddiu, ori
            v = get(rs); writes = rt
            if v:
                lo16 = (w & 0xFFFF) if op == 13 else imm    # an offset on an indexed address stays in its object ('xa' keeps its base)
                new = frozenset(('xa', a) if k == 'xa' else ('a' if k == 'h' else 'xa' if k == 'xh' else k, (a | lo16 if op == 13 else a + lo16) & 0xFFFFFFFF) for k, a in v)
                new = frozenset(x for x in new if in_region(x[1])) or None
                if new and len(new) > CAP: new = _widen(new, esc) or None
        elif op in LOADS and rs == 29 and op in (35, 55, 30):   # a reload from the frame (lw/ld/lq): the spilled value
            writes = rt; new = s.get(('sp', imm))
        elif op in STORES and rs == 29 and op in (43, 63, 31):  # a spill to the frame (sw/sd/sq): followed, not an escape
            if get(rt): s[('sp', imm)] = get(rt)
            else: s.pop(('sp', imm), None)
        elif op in LOADS:
            for a in addr_of(rs):
                if in_region(a): reads.add((a, LOADS[op]))
            if rs == 28: out['gpload'] += 1
            if op in (26, 27, 34, 38): use_escape(rt)
            writes = rt if op not in (49, 53, 54) else None
        elif op in STORES:
            for a in addr_of(rs):
                if in_region(a): out['written'].add((a, a + STORES[op]))
            for a in indexed(rs):
                if in_region(a): out['escaped'].add(a)
            if rs == 28: out['gpstore'] += 1
            if op not in (57, 61, 62): use_escape(rt)    # the stored value (not the FPU/VU register stores)
        elif op == 0 and fn in (0x21, 0x25, 0x2D) and (rt == 0 or rs == 0):   # move
            src = rs or rt; writes = rd; new = get(src)
        elif op == 0 and fn in (0x21, 0x2D) and bool(get(rs)) != bool(get(rt)):   # addu/daddu of an index to an address: ('x', base)
            writes = rd; new = frozenset(('xh' if k in ('h', 'xh') else 'xa', a) for k, a in (get(rs) or get(rt)))
        else:
            if op == 47 or op == 51: pass                # cache, pref: the base only
            elif op in (17, 18) and rs in (4, 5, 6): use_escape(rt)   # mtc1/ctc1, qmtc2/ctc2
            elif op == 0 and fn == 12: use_escape(4, 5, 6, 7)          # syscall
            elif op == 0 and fn == 8 and rs == 31: pass   # jr ra: the return value escapes after its delay slot (below)
            elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23): pass   # a comparison or branch: nothing can reach memory through it
            elif op == 0 and fn in (0x2A, 0x2B, 0x18, 0x19, 0x1A, 0x1B): pass   # slt/sltu, mult/div: a flag, a product
            elif op in (10, 11): pass                                      # slti/sltiu
            elif op == 0 or op == 28: use_escape(rs, rt)
            elif op in (8, 12, 14, 24): use_escape(rs)                   # addi, andi, xori, daddi: rt is the result
            if op == 0 and fn not in (8, 12, 13): writes = rd
            elif op == 28: writes = rd
            elif op in (8, 10, 11, 12, 14, 24): writes = rt
            elif op in (17, 18) and rs in (0, 1, 2): writes = rt
            elif op == 16 and rs == 0: writes = rt
        if writes:
            if new: s[writes] = new
            else: s.pop(writes, None)
        if pc - 4 >= f and wd(pc - 4) == 0x03E00008: use_escape(2)   # the delay slot of jr ra: the return value (v0)
        if pc in calls:                              # the arguments the callee reads (a dead value left in a0-t3 goes nowhere)
            use_escape(*_callee_args(pc, wd))
            for r in CALL_KILL: s.pop(r, None)
        for n in succ.get(pc, []):                       # join: the union of the possible addresses (a register absent on a path
            if n not in st: st[n] = s; work.append(n); continue   # holds no data address there); past CAP they escape
            o = st[n]; m = dict(o)
            for r, v in s.items():
                u = o.get(r, frozenset()) | v
                if len(u) > CAP: u = _widen(u, esc)
                m[r] = u
            if m != o: st[n] = m; work.append(n)

def scan():
    b, wd = _image()
    L, S = _labels()
    out = {'written': set(), 'escaped': set(), 'hiesc': set(), 'reads': {}, 'gpload': 0, 'gpstore': 0}
    funcs = [a for a in L if CODE_LO <= a < CODE_HI]
    for i, f in enumerate(funcs):
        end = funcs[i + 1] if i + 1 < len(funcs) else CODE_HI
        scan_function(f, end, wd, out)
    for a in range(REGION[0], min(REGION[1], 0x405700), 4):     # pointer tables in the data image (.bss is zero)
        v = wd(a)
        if in_region(v): out['escaped'].add(v)
    # writable: written bytes, objects of escaped addresses, windows of escaped upper halves
    wr = list(out['written'])
    E = sorted(a for a in out['escaped'] if in_region(a))
    for k, a in enumerate(E):                    # from the escaped address to the next symbol or escaped address after it
        i = bisect.bisect_right(S, a)
        hi = min(S[i] if i < len(S) else REGION[1], E[k + 1] if k + 1 < len(E) else REGION[1])
        if hi <= a: hi = a + 4
        wr.append((a, min(hi, REGION[1])))
    for h in out['hiesc']: wr.append((max(h - 0x8000, REGION[0]), min(h + 0x8000, REGION[1])))
    wr.sort(); merged = []
    for lo, hi in wr:
        if lo >= hi: continue
        if merged and lo <= merged[-1][1]: merged[-1][1] = max(merged[-1][1], hi)
        else: merged.append([lo, hi])
    never = []; cur = REGION[0]
    for lo, hi in merged:
        if lo > cur: never.append((cur, lo))
        cur = max(cur, hi)
    if cur < REGION[1]: never.append((cur, REGION[1]))
    return never, out

def cached():
    """never-written ranges, cached in build/mipsdiff/neverwritten.json (keyed by the ELF, labels and symbols)"""
    h = hashlib.sha1()
    for p in ('orig/SLPS_256.60', 'build/labels.json', 'config/symbol_addrs.txt', 'config/mipsdiff_dataobjs.tsv', 'scripts/mipsdiff/neverwritten.py'):
        h.update(open(os.path.join(R, p), 'rb').read())
    key = h.hexdigest()[:16]; path = os.path.join(R, 'build/mipsdiff/neverwritten.json')
    try:
        j = json.load(open(path))
        if j['key'] == key: return [tuple(x) for x in j['never']], {int(k): [tuple(x) for x in v] for k, v in j['reads'].items()}
    except (OSError, ValueError, KeyError): pass
    never, out = scan()
    reads = {f: sorted(v) for f, v in out['reads'].items() if v}
    os.makedirs(os.path.dirname(path), exist_ok=True)
    json.dump({'key': key, 'never': never, 'reads': {str(k): v for k, v in reads.items()},
               'stats': {'gpload': out['gpload'], 'gpstore': out['gpstore'], 'escaped': len(out['escaped']), 'hiesc': len(out['hiesc'])}}, open(path, 'w'))
    return never, reads

def is_never(never, a):
    i = bisect.bisect_right(never, (a, 1 << 40)) - 1
    return i >= 0 and never[i][0] <= a < never[i][1]

if __name__ == '__main__':
    never, reads = cached()
    if '--reads' in sys.argv:
        f = int(sys.argv[sys.argv.index('--reads') + 1], 16)
        for a, n in reads.get(f, []): print('0x%X %d %s' % (a, n, 'never-written' if is_never(never, a) else 'writable'))
        sys.exit(0)
    j = json.load(open(os.path.join(R, 'build/mipsdiff/neverwritten.json')))
    tot = sum(h - l for l, h in never)
    dat = sum(max(0, min(h, 0x3D4700) - max(l, 0x358400)) for l, h in never)
    print('never written: %d ranges, %d bytes (%d in .data 0x358400-0x3D4700); stats %s' % (len(never), tot, dat, j['stats']))
