"""Classify how a nonmatching/<unit>.c differs from the original: `register` (same length, every differing word differs only in register fields),
`structural` (length, opcode, immediate/offset, or function differs) or `exact` / `error`. Compiles the file standalone with the project flags
(b198, -O4,p) through scripts/gap.sh like the build and compares with the original ELF like calibrate.py (relocated words masked).
Usage: python3 -I scripts/diffkind.py UNIT ADDR SIZE   e.g. fun_001a3f30 0x1A3F30 416   Prints one line: <kind> <differing words>/<total>"""
import os, subprocess, struct, sys
sys.path.append(os.path.dirname(os.path.abspath(__file__)))
import calibrate as C
unit, addr, size = sys.argv[1], int(sys.argv[2], 0), int(sys.argv[3], 0)
sym = 'FUN_%08x' % addr
for _l in open('config/symbol_addrs.txt'):   # renamed functions (fn.py rename) keep their address, not their FUN_ name
    _m = __import__('re').match(r'(\w+) = (0x[0-9A-Fa-f]+);', _l)
    if _m and int(_m.group(2), 16) == addr and not _m.group(1).startswith(('g_', 'D_')): sym = _m.group(1); break
o = os.path.abspath('build/diffkind_%s.o' % unit)
if os.path.exists(o): os.remove(o)
# same pipeline and flags as the build (Makefile CFLAGS through scripts/gap.sh: fixed environment and path, mwccgap), so the kind agrees with fn.py check
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
subprocess.run([R + '/scripts/gap.sh', 'mwcps2-3.0.1b198-051011', os.path.abspath('nonmatching/%s.c' % unit), o, '-O4,p', '-i', R + '/src', '-i', R + '/include'],
               capture_output=True)
try:
    new, rel = C.extract(o, sym, size)
except Exception:
    # the function may carry a renamed symbol: take the first function symbol
    print('error'); sys.exit(0)
orig = C.original(addr, size)
while len(orig) > len(new) and orig[-4:] == b'\0\0\0\0': orig = orig[:-4]   # the queue size includes the alignment padding after the function (nop words); ours has none
if len(new) != len(orig): print('structural length %d/%d words' % (len(new) // 4, len(orig) // 4)); sys.exit(0)
def regonly(a, b):
    if a == b: return True
    op = a >> 26
    if op != b >> 26: return False
    if op == 0: return (a & 0x7FF003F) & ~0x3E00000 == (b & 0x7FF003F) & ~0x3E00000 and (a & 0x3F) == (b & 0x3F) and ((a >> 6) & 31) == ((b >> 6) & 31) if False else ((a & 0x3F) == (b & 0x3F) and ((a >> 6) & 31) == ((b >> 6) & 31))
    if op in (2, 3): return False
    if op == 0x11: return (a & 0x3F) == (b & 0x3F) and (a >> 21 & 31) == (b >> 21 & 31) and (a >> 6 & 31) != 99
    return (a & 0xFFFF) == (b & 0xFFFF)          # I-type: rs/rt may differ, immediate/offset must not
bad = reg = 0
for i in range(len(orig) // 4):
    a, = struct.unpack_from('<I', orig, i * 4); b, = struct.unpack_from('<I', new, i * 4)
    if i in rel:
        m = 0xFC000000 if (a >> 26) in (2, 3) else 0xFFFF0000; a &= m; b &= m
    if a != b:
        if regonly(a, b): reg += 1
        else: bad += 1
print('exact' if not bad and not reg else ('register %d/%d' % (reg, len(orig) // 4) if not bad else 'structural %d non-register, %d register of %d words' % (bad, reg, len(orig) // 4)))
