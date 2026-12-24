"""Functions the C units define, with their PS2 addresses (for the port's code-pointer census and link).

A unit can define more than one function: entry points that build/labels.json does not list as starts (script command
handlers, op-table entries placed right after another function). Code pointers in data reach them, so the port must know
them as function starts with the C name, or a pointer to one stays a MIPS address and traps (the frame-1182 stop:
result_runScript into func_0017AEC0 of src/fun_0017ae90.c).

c_functions() -> {address: name} for every function definition in src/*.c, nonmatching/*.c and port/game/fix/*.c whose
address is known: by config/symbol_addrs.txt (type:func, or any name at a code-range address) or by an address-carrying name (func_XXXXXXXX, FUN_XXXXXXXX).
Usage: python3 -I scripts/cstarts.py [--missing]   (--missing: only those not in build/labels.json)"""
import glob, json, os, re, sys

R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CODE_LO, CODE_HI = 0x100000, 0x358400
DEF = re.compile(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\((?:[^;{()]|\([^;{()]*\))*\)\s*\{', re.M)   # (one nesting: PORT_REGW(long) a)
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
ADDRNAME = re.compile(r'(?:func|FUN)_([0-9A-Fa-f]{8})')


def _funcs():
    f = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+);(.*)', l)
        if m and ('type:func' in m.group(3) or CODE_LO <= int(m.group(2), 16) < CODE_HI): f[m.group(1)] = int(m.group(2), 16)
    return f   # a name in the code range without type:func is a renamed entry point (func_00141980 -> com_checkEndOpDone, the
               # attract-demo trap of 2026-12-24): the C definition with that name is still the function at that address


def c_functions():
    sym = _funcs(); out = {}
    paths = sorted(glob.glob(os.path.join(R, 'src/*.c')) + glob.glob(os.path.join(R, 'nonmatching/*.c'))
                   + glob.glob(os.path.join(R, 'port/game/fix/*.c')))
    for p in paths:
        for m in DEF.finditer(COMMENT.sub('', open(p).read())):
            n = m.group(1)
            if n in ('if', 'for', 'while', 'switch', 'return', 'sizeof'): continue
            a = sym.get(n)
            if a is None:
                hm = ADDRNAME.fullmatch(n)
                if hm: a = int(hm.group(1), 16)
            if a is not None and CODE_LO <= a < CODE_HI: out.setdefault(a, n)
    return out


def missing():
    lab = {int(k, 16) for k in json.load(open(os.path.join(R, 'build/labels.json')))}
    return {a: n for a, n in c_functions().items() if a not in lab}


if __name__ == '__main__':
    if any(a not in ('--missing',) for a in sys.argv[1:]): print(__doc__, file=sys.stderr); sys.exit(2)
    d = missing() if '--missing' in sys.argv else c_functions()
    for a in sorted(d): print('0x%06X\t%s' % (a, d[a]))
    print('# %d functions' % len(d), file=sys.stderr)
