"""EE hardware access census for the port: every game function whose original code forms an address in the EE register, VU or GS
privileged ranges (0x10000000-0x10010000, 0x11000000-0x11010000, 0x12000000-0x12002000; lui + 16-bit offset within 40
instructions, as scripts/pathcensus.py), and how its C spells each access. In the port only two spellings reach the platform layer
(include/ee_hw.h, port/platform): the EE_HW_R32/EE_HW_W32 macros and the symbol g_1000a000 (port/include/port_prelude.h). Any other
spelling is a raw access to an address the port has no memory at (bad memory access): a literal like
`*(volatile unsigned int *)0x1000A000` (0x32E0F0 at frame 3768 of the attract demo, 2026-12-24), or another symbol at a register
address. Kinds per function:
  ok        every hardware address the code forms is spelled through EE_HW_R32/EE_HW_W32 or a routed symbol
  raw       a literal or symbol in the hardware ranges outside the macros (fix: EE_HW_R32(D2_CHCR) etc., byte-identical under
            CodeWarrior; make verify)
  computed  the binary forms a hardware address the C does not spell (built from a table or arithmetic): check by hand
  no-c      no C for the function (asm or library code: the port runs a host version, a stub, or traps)
Usage: python3 -I scripts/hwcensus.py [--check | --keys | --fix FILE...]
  --check   exit 1 on any raw or computed function; one line each
  --keys    machine-readable findings (raw and computed), one per line: path, function, kind (hw-raw, hw-computed), subject,
            detail (scripts/portfixes.py record reads these after every commit)
  --fix     rewrite each raw literal access of a register include/ee_hw.h names in FILE: `*(volatile T *)0xADDR = v` ->
            EE_HW_W32(NAME, v), a read -> EE_HW_R32(NAME), and #include "ee_hw.h" added; prints the count. The caller must
            verify the bytes (fn.py check UNIT): the macros' cast is unsigned int, which can change code after a signed compare."""
import collections, json, os, re, struct, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
A = sys.argv[1:]
if not (A in ([], ['--check'], ['--keys']) or (len(A) >= 2 and A[0] == '--fix')): print(__doc__); sys.exit(2)
CHECK = '--check' in A; KEYS = '--keys' in A

def ee_hw_names():
    """{address: NAME} of the registers include/ee_hw.h defines"""
    out = {}
    for l in open(os.path.join(R, 'include/ee_hw.h')):
        m = re.match(r'#define\s+(\w+)\s+0x([0-9A-Fa-f]{8})\b', l)
        if m: out.setdefault(int(m.group(2), 16), m.group(1))
    return out

def fix_file(path):
    """rewrite the raw literal accesses of named registers in path; returns the number rewritten"""
    names = ee_hw_names(); t = open(path).read(); n = 0
    cast = r'\*\s*\(\s*volatile\s+(?:unsigned\s+|signed\s+)?(?:int|long)\s*\*\s*\)\s*0x([0-9A-Fa-f]{8})\b'
    def w(m):
        nonlocal n
        a = int(m.group(1), 16)
        if a not in names: return m.group(0)
        n += 1; return 'EE_HW_W32(%s, %s);' % (names[a], m.group(2).strip())
    t = re.sub(r'\(?' + cast + r'\)?\s*=(?!=)\s*([^;]+);', w, t)
    def r(m):
        nonlocal n
        a = int(m.group(1) or m.group(2), 16)
        if a not in names: return m.group(0)
        n += 1; return 'EE_HW_R32(%s)' % names[a]
    t = re.sub(r'\(\s*' + cast + r'\s*\)|' + cast, r, t)     # `(*(volatile int *)0x...)` or the bare form
    if n and not re.search(r'#include\s+"ee_hw.h"', t):
        inc = list(re.finditer(r'^#include[^\n]*\n', t, flags=re.M))
        at = inc[-1].end() if inc else 0
        t = t[:at] + '#include "ee_hw.h"\n' + t[at:]
    if n: open(path, 'w').write(t)
    return n

if A and A[0] == '--fix':
    tot = 0
    for f in A[1:]:
        k = fix_file(f); tot += k; print('%s: %d access%s rewritten' % (f, k, '' if k == 1 else 'es'))
    sys.exit(0 if tot else 1)
RANGES = ((0x10000000, 0x10010000), (0x11000000, 0x11010000), (0x12000000, 0x12002000))
ROUTED_SYMS = {'g_1000a000'}
inhw = lambda a: any(l <= a < h for l, h in RANGES)
E = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read(); BASE = 0xFFF00
W = lambda a: struct.unpack_from('<I', E, a - BASE)[0]
sx = lambda v: v - 0x10000 if v & 0x8000 else v
L = json.load(open(os.path.join(R, 'build/labels.json')))
kind = {int(a, 16): v for a, v in L.items()}; starts = sorted(kind)
import bisect
fn_of = lambda pc: starts[bisect.bisect_right(starts, pc) - 1]
names = {}; hwsyms = {}
for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
    m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
    if m:
        a = int(m.group(2), 16); names.setdefault(a, m.group(1))
        if inhw(a): hwsyms[m.group(1)] = a
# 1. the binary: hardware addresses each game function forms
hits = collections.defaultdict(set)
hi = {}; age = {}
for pc in range(0x100000, 0x3D4700, 4):
    if pc in kind: hi.clear(); age.clear()
    w = W(pc); op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31
    for r in list(age):
        age[r] += 1
        if age[r] > 40: del age[r]; hi.pop(r, None)
    if op == 15: hi[rt] = (w & 0xFFFF) << 16; age[rt] = 0; continue
    if rs in hi and 32 <= op <= 63 and op not in (50, 58):       # a load or store through lui + offset (not lwc2/swc2 slots)
        a = (hi[rs] + sx(w & 0xFFFF)) & 0xFFFFFFFF
        f = fn_of(pc)
        if inhw(a) and kind.get(f) == 'game': hits[f].add(a)
    if rs in hi and op in (9, 25) and rt != rs:                   # addiu: the address moves to another register (a computed base)
        hi[rt] = (hi[rs] + sx(w & 0xFFFF)) & 0xFFFFFFFF; age[rt] = 0
    elif op in (9, 25, 13) and rt in hi and rt != rs: hi.pop(rt, None)   # the register now holds something else
# 2. the C: which file defines each function, and how it spells hardware addresses
sys.path.insert(0, os.path.join(R, 'scripts')); argv0 = sys.argv; sys.argv = sys.argv[:1]
import passthrough_census as PC
sys.argv = argv0
where = {}
for d in ('src', 'nonmatching'):
    for f in sorted(os.listdir(os.path.join(R, d))):
        if f.endswith('.c'):
            for n, *_ in PC.defs_in(os.path.join(R, d, f)): where.setdefault(n, '%s/%s' % (d, f))
def spellings(path):
    """(raw spellings, routed spellings) of hardware addresses in a C file (comments and #ifdef __MWERKS__ blocks aside)"""
    t = re.sub(r'/\*.*?\*/|//[^\n]*', '', open(os.path.join(R, path), errors='replace').read(), flags=re.S)
    t = re.sub(r'#ifdef\s+__MWERKS__\b.*?(?=#else|#endif)', '', t, flags=re.S)
    routed = set(); raw = set()
    for m in re.finditer(r'EE_HW_[RW]32\s*\(\s*([^,)]+)', t): routed.add(m.group(1).strip())
    inside = ' '.join(m.group(0) for m in re.finditer(r'EE_HW_[RW]32\s*\([^;]*', t))
    for m in re.finditer(r'\*\s*\)\s*\(?\s*0x(1[012]00[0-9A-Fa-f]{4})\b', t):   # a literal used as a pointer: `(T *)0x1000A000`
        a = int(m.group(1), 16)
        if inhw(a) and m.group(0) not in inside: raw.add('0x%X' % a)
    for s, a in hwsyms.items():
        if re.search(r'\b%s\b' % s, t): (routed if s in ROUTED_SYMS else raw).add(s)
    return raw, routed
out = collections.defaultdict(list); keys = []
for f in sorted(hits):
    nm = names.get(f, 'FUN_%08x' % f); path = where.get(nm)
    addrs = ' '.join('0x%X' % a for a in sorted(hits[f]))
    if not path: out['no-c'].append('%s (0x%X): %s' % (nm, f, addrs)); continue
    raw, routed = spellings(path)
    if raw:
        out['raw'].append('%s (0x%X) %s: forms %s; raw spelling %s' % (nm, f, path, addrs, ', '.join(sorted(raw))))
        keys.append((path, nm, 'hw-raw', ','.join(sorted(raw)), 'forms %s; raw spelling (bad memory access in the port)' % addrs))
    elif not routed:
        out['computed'].append('%s (0x%X) %s: forms %s, spelled nowhere in the C' % (nm, f, path, addrs))
        keys.append((path, nm, 'hw-computed', addrs, 'forms %s, spelled nowhere in the C: check by hand' % addrs))
    else: out['ok'].append('%s (0x%X) %s: %s via %s' % (nm, f, path, addrs, ', '.join(sorted(routed))))
bad = out['raw'] + out['computed']
if KEYS:
    for k in keys: print('\t'.join(k))
    sys.exit(0)
if CHECK:
    for k in ('raw', 'computed'):
        for l in out[k]: print('%s\t%s' % (k, l))
    print('# hw census: %d game functions form hardware addresses: %d ok, %d raw, %d computed, %d no C'
          % (len(hits), len(out['ok']), len(out['raw']), len(out['computed']), len(out['no-c'])))
    sys.exit(1 if bad else 0)
for k in ('raw', 'computed', 'no-c', 'ok'):
    for l in out[k]: print('%-8s %s' % (k, l))
print('# %d game functions form hardware addresses: %s' % (len(hits), ', '.join('%s %d' % (k, len(out[k])) for k in ('ok', 'raw', 'computed', 'no-c'))))
