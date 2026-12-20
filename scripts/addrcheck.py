"""Static address check of the nonmatching attempts: every global address an attempt's compiled code refers to must be one the
original code of the same functions refers to.

  python3 -I scripts/addrcheck.py [UNIT ...]      report (all attempts by default)
  python3 -I scripts/addrcheck.py --check         exit 1 on any address the original does not use (scripts/passthrough_census.py
                                                   --check runs it)

Attempt side: the object scripts/check_nonmatching.py builds (build/nmcheck/<unit>.o, the build's own pipeline; rebuilt here when
the .c is newer). Relocations against external symbols, resolved with config/symbol_addrs.txt (or the address in a FUN_/g_/D_
name): R_MIPS_HI16 + R_MIPS_LO16 pairs (symbol + the pair's addend) are data references, R_MIPS_26 call targets. Symbols the
attempt defines itself (its functions, private data, string literals) are not global addresses and are skipped.
Original side: the functions the attempt defines, at their original addresses (to the next function start in build/labels.json):
every lui followed by an addiu/ori/load/store on that register (the full address, the low half sign-extended as the CPU does),
every jal target and every j target outside the function (a tail call).
Both sides' targets form one set (the relocation targets): a function address the attempt loads for a jalr passes when the
original calls it, and the other way round. A data address that the original never forms means the C names a different object: e.g. a symbol whose address was computed from a
lui without the low half's sign (0x10000 off: fun_0014e3f0's g_3a97e0 for 0x3997E0, found by mipsdiff). A call target the original
never calls is a wrong callee. Exceptions, with their reason: config/addrcheck_known.tsv (unit, kind, address, reason)."""
import json, os, re, struct, subprocess, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
BASE = 0xFFF00
def W(a): return struct.unpack_from('<I', ELF, a - BASE)[0]
def sx(v): return v - 0x10000 if v & 0x8000 else v
CODE_LO, CODE_HI = 0x100000, 0x358400

_syms = None
def syms():
    global _syms
    if _syms is None:
        _syms = {}
        for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);', l)
            if m: _syms[m.group(1)] = int(m.group(2), 16)
    return _syms

def addr_of(name):
    s = syms()
    if name in s: return s[name]
    m = re.fullmatch(r'(?:FUN|D|g|s|func|jtbl|lbl)_([0-9A-Fa-f]{6,8})', name)
    return int(m.group(1), 16) if m else None

_starts = None
def func_end(a):
    global _starts
    if _starts is None:
        _starts = sorted(int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json'))))
    import bisect
    i = bisect.bisect_right(_starts, a)
    return min(_starts[i] if i < len(_starts) else CODE_HI, CODE_HI)

def original_refs(lo, hi):
    """(data addresses, call targets) the original forms in [lo, hi)"""
    data, calls, hi_ = set(), set(), {}
    for pc in range(lo, hi, 4):
        w = W(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        if op == 15: hi_[rt] = imm << 16; continue
        if op in (2, 3):                                   # jal, and j (a tail call; j inside the function is not a call target)
            t = (pc & 0xF0000000) | ((w & 0x3FFFFFF) << 2)
            if op == 3 or not (lo <= t < hi): calls.add(t)
            continue
        if rs in hi_ and op in (9, 13, 25) or rs in hi_ and 32 <= op <= 63:
            data.add((hi_[rs] + (imm if op == 13 else sx(imm))) & 0xFFFFFFFF)
    return data, calls

def parse_obj(path):
    """(defined function symbols {name: (value, size)}, [(kind, symbol, address)]) from a little-endian ELF32 REL object"""
    b = open(path, 'rb').read()
    shoff, = struct.unpack_from('<I', b, 0x20); shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 0x2E)
    sh = [struct.unpack_from('<IIIIIIIIII', b, shoff + i * shentsize) for i in range(shnum)]
    def name(off, strtab): e = b.index(b'\0', strtab + off); return b[strtab + off:e].decode()
    secname = lambda i: name(sh[i][0], sh[shstrndx][4])
    symtab = next(i for i, s in enumerate(sh) if s[1] == 2)
    strtab = sh[sh[symtab][6]][4]
    S = []
    for k in range(sh[symtab][5] // 16):
        nm, val, size, info, other, shndx = struct.unpack_from('<IIIBBH', b, sh[symtab][4] + 16 * k)
        S.append((name(nm, strtab) if nm else '', val, size, info >> 4, info & 15, shndx))
    funcs = {s[0]: (s[1], s[2]) for s in S if s[4] == 2 and s[5] != 0}
    refs = []
    for i, s in enumerate(sh):
        if s[1] != 9 or not secname(s[7]).startswith('.text'): continue   # SHT_REL against a text section
        tgt = sh[s[7]]; pend = {}
        for k in range(s[5] // 8):
            off, info = struct.unpack_from('<II', b, s[4] + 8 * k); typ = info & 255; si = info >> 8
            sym = S[si]
            if sym[5] != 0: continue                                       # defined here: private data, own functions, strings
            insn, = struct.unpack_from('<I', b, tgt[4] + off)
            if typ == 5: pend[si] = insn & 0xFFFF
            elif typ == 6:
                a = addr_of(sym[0])
                if a is None: refs.append(('unresolved', sym[0], None)); continue
                hi = pend.get(si)
                refs.append(('data', sym[0], (a + ((hi << 16) if hi is not None else 0) + sx(insn & 0xFFFF)) & 0xFFFFFFFF))
            elif typ == 4:
                a = addr_of(sym[0])
                refs.append(('call', sym[0], a if a is None else (a + ((insn & 0x3FFFFFF) << 2)) & 0xFFFFFFFF))
    return funcs, refs

def build(units):
    stale = [u for u in units if not os.path.exists(os.path.join(R, 'build/nmcheck', u + '.o')) or
             os.path.getmtime(os.path.join(R, 'build/nmcheck', u + '.o')) < os.path.getmtime(os.path.join(R, 'nonmatching', u + '.c'))]
    if stale:
        subprocess.run([sys.executable, '-I', os.path.join(R, 'scripts/check_nonmatching.py')] + stale, capture_output=True, cwd=R)

def check_unit(u):
    """[(kind, symbol, address, detail)] of references the original does not form"""
    o = os.path.join(R, 'build/nmcheck', u + '.o')
    if not os.path.exists(o): return [('nobuild', '-', None, 'the attempt does not compile (scripts/check_nonmatching.py)')]
    funcs, refs = parse_obj(o)
    data, calls = set(), set(); seen = []
    for f in funcs:
        a = addr_of(f)
        if a is None or not (CODE_LO <= a < CODE_HI): continue
        d, c = original_refs(a, func_end(a)); data |= d; calls |= c; seen.append(f)
    if not seen: return [('nofunc', '-', None, 'no function with an original address')]
    out = []
    for kind, sym, a in refs:
        if kind == 'unresolved': out.append((kind, sym, None, 'no address for this symbol')); continue
        if kind == 'data' and a not in data | calls:               # a function's address taken (lui/addiu + jalr) counts as its call
            near = sorted(data, key=lambda x: abs(x - a))[:1]
            hint = ''
            for d_ in (-0x10000, 0x10000):
                if a + d_ in data: hint = ' (the original uses 0x%X: %+#x, a lui without the low half\'s sign?)' % (a + d_, d_)
            out.append(('data', sym, a, 'not formed by the original%s%s' % (hint, '; nearest 0x%X' % near[0] if near and not hint else '')))
        if kind == 'call' and a not in calls | data:
            out.append(('call', sym, a, 'not called by the original'))
    return out

def known():
    p = os.path.join(R, 'config/addrcheck_known.tsv'); k = {}
    for l in open(p) if os.path.exists(p) else []:
        c = l.rstrip('\n').split('\t')
        if len(c) >= 4 and not l.startswith('#'): k[(c[0], c[1], c[2].lower())] = c[3]
    return k

def run(units, quiet=False):
    build(units)
    K = known(); lines = []; bad = 0; seen = set()
    for u in units:
        for kind, sym, a, det in check_unit(u):
            key = (u, kind, ('0x%x' % a) if a is not None else sym.lower()); seen.add(key)
            tag = 'known' if key in K else 'NEW'
            if tag == 'NEW': bad += 1
            lines.append('%s\t%s\t%s\t%s\t%s\t%s' % (tag, u, kind, sym, '0x%X' % a if a is not None else '-', det + ('; ' + K[key] if key in K else '')))
    gone = [k for k in K if k[0] in units and k not in seen]
    for k in gone: lines.append('GONE\t%s\t%s\t%s\t(no longer found: remove it from config/addrcheck_known.tsv)' % k)
    lines.append('# address check: %d attempts, %d references the original does not use (%d known)' % (len(units), bad + sum(1 for l in lines if l.startswith('known')), sum(1 for l in lines if l.startswith('known'))))
    return lines, bad > 0

def all_units():
    return sorted(f[:-2] for f in os.listdir(os.path.join(R, 'nonmatching')) if f.endswith('.c'))

if __name__ == '__main__':
    a = sys.argv[1:]
    chk = '--check' in a; a = [x for x in a if x != '--check']
    if any(x.startswith('-') for x in a): print(__doc__); sys.exit(2)
    lines, bad = run(a or all_units())
    print('\n'.join(l for l in lines if not chk or not l.startswith('known')))
    sys.exit(1 if (bad and chk) else 0)
