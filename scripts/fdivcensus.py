#!/usr/bin/env python3
"""Census of the divider and square-root sites of the original code (docs/FLOAT-AUDIT.md section 7): every FPU div.s, sqrt.s,
rsqrt.s and VU0 VDIV, VSQRT, VRSQRT in 0x100000-0x3D4700, with its function, the function's subsystem (name prefix, FLOAT-AUDIT
section 1), and where each operand comes from, traced backwards inside the function (at most TRACE instructions, stopping at a
branch target or a call):
  const 0x42C80000 (100.0)   a constant (lui/ori + mtc1, or lwc1 from a never-written data word)
  int8u/int8/int16u/int16/int32 (from)   cvt.s.w of an integer whose load (lb/lbu/lh/lhu/lw) or immediate was found
  int(?)                     cvt.s.w of an integer whose origin was not found
  float                      anything else (a float load, an arithmetic result, an argument)
The float table (config/eefloat_table.txt, groups in scripts/mipsdiff/eetable.py, docs/PORT.md 'Float table') can cover a site
only when every operand is a constant or a bounded integer: the census marks such sites `finite` with the number of operand
combinations, the others `model`. The products that use the gameplay quotients are in the table too (eetable.py), from the
source rather than from this census: a division-only table makes damage worse (the hardware's low products and high quotients
mostly cancel; docs/FLOAT-AUDIT.md section 7). config/fdiv_census.tsv is this census with --all.

  python3 -I scripts/fdivcensus.py [--tsv OUT] [--all]     print the census (gameplay subsystems; --all every site)
"""
import bisect, json, os, re, struct, sys
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CODE = (0x100000, 0x3D4700)
TRACE = 40
GAMEPLAY = ('actor_', 'com_', 'bullet_', 'side_', 'rand_', 'challenge_', 'practice_', 'obj_', 'cam_')
INTRANGE = {'lb': (-128, 127), 'lbu': (0, 255), 'lh': (-32768, 32767), 'lhu': (0, 65535)}
# dividends the trace cannot bound, bounded from the matched source instead: site -> (values, range, the source)
SOURCE = {
    0x18C1BC: (127, '100 - t, t = (v >> 1) * 5 + 25 for a u8 v >= 3: -560..70 step 5', 'actor_getComboDamageScale'),
    0x18C264: (65536, 'a short (the health): -32768..32767', 'actor_getHealthDamageScale'),
    0x18C434: (264, 's0 + s2: a damage-table byte plus (int)(9 * rand) - 4: -4..259', 'actor_calcAttackDamage'),
    0x18C578: (256, 's0, a byte: 0..255', 'actor_calcAttackParam9Loss'),
}

def load_elf():
    b = open(os.path.join(R, 'orig/SLPS_256.60'), 'rb').read()
    phoff, phnum = struct.unpack_from('<I', b, 28)[0], struct.unpack_from('<H', b, 44)[0]
    segs = []
    for i in range(phnum):
        t, off, va, _, fsz, _, _, _ = struct.unpack_from('<8I', b, phoff + 32 * i)
        if t == 1: segs.append((va, b[off:off + fsz]))
    def word(a):
        for va, d in segs:
            if va <= a < va + len(d) - 3: return struct.unpack_from('<I', d, a - va)[0]
        return None
    return word

def names():
    out = {}
    for l in open(os.path.join(R, 'config/symbol_addrs.txt')):
        m = re.match(r'(\w+) = 0x([0-9A-Fa-f]+);', l)
        if m: out.setdefault(int(m.group(2), 16), m.group(1))
    return out

def fval(u): return struct.unpack('<f', struct.pack('<I', u))[0]

def sites(word):
    out = []
    for a in range(CODE[0], CODE[1], 4):
        w = word(a)
        if w is None: continue
        op = w >> 26
        if op == 0x11 and (w >> 21) & 31 == 16 and (w & 63) in (3, 4, 22):         # COP1 .s div / sqrt / rsqrt
            k = {3: 'div.s', 4: 'sqrt.s', 22: 'rsqrt.s'}[w & 63]
            ft, fs = (w >> 16) & 31, (w >> 11) & 31
            out.append((a, k, [('fs', fs)] if k == 'div.s' or k == 'rsqrt.s' else [], [('ft', ft)]))
        elif op == 0x12 and (w >> 25) & 1 and (w & 0x3C) == 0x3C and (((w >> 6) & 31) << 2 | (w & 3)) in (0x38, 0x39, 0x3A):
            idx = ((w >> 6) & 31) << 2 | (w & 3)
            k = {0x38: 'vdiv', 0x39: 'vsqrt', 0x3A: 'vrsqrt'}[idx]
            out.append((a, k, [], []))
    return out

# ------------------------------------------------------------------ backward operand trace (FPU only; VU operands: 'vf')
def trace_f(word, a, reg, lo):
    """origin of FPU register reg at address a (exclusive), not before lo"""
    p = a - 4; ireg = None
    while p >= lo and a - p <= 4 * TRACE:
        w = word(p); op = w >> 26
        if op == 0x11:
            rs, ft, fs, fd, fn = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31, w & 63
            if rs == 4 and fs == reg:                                         # mtc1 rt, reg
                return trace_g(word, p, ft, lo, float_bits=True)
            if rs == 20 and fn == 32 and fd == reg:                           # cvt.s.w reg, fs
                return ('int',) + trace_int_in_f(word, p, fs, lo)
            if rs == 16 and fd == reg and fn == 0 and fs == ft == reg:        # add.s r, r, r of an integer: CodeWarrior's
                t = trace_f(word, p, fs, lo)                                  # unsigned conversion (x >> 1 | x & 1, cvt, double)
                if t[0] == 'int': return ('int', 'u32', None)
                return ('float', 'op 0')
            if rs == 16 and fd == reg and fn not in (24, 25, 26, 28, 29, 30, 31) and fn < 48:
                if fn == 6: reg = fs; p -= 4; continue                        # mov.s: follow
                return ('float', 'op %d' % fn)
        if op == 0x31 and (w >> 16) & 31 == reg:                              # lwc1 reg, off(base)
            base, off = (w >> 21) & 31, w & 0xFFFF
            off = off - 0x10000 if off & 0x8000 else off
            hb = hi_of(word, p, base, lo)
            if hb is not None:
                v = word((hb + off) & 0xFFFFFFFF)
                return ('const', v) if v is not None else ('float', 'load')
            return ('float', 'load')
        if op in (0x02, 0x03) or (op == 0 and (w & 63) in (8, 9)): return ('float', 'call/jump')
        p -= 4
    return ('float', '?')

def hi_of(word, a, reg, lo):
    p = a - 4
    while p >= lo and a - p <= 4 * TRACE:
        w = word(p)
        if w >> 26 == 0x0F and (w >> 16) & 31 == reg: return (w & 0xFFFF) << 16
        if w >> 26 in (0x09, 0x08, 0x0D, 0x23, 0x2B) and (w >> 16) & 31 == reg: return None
        if w >> 26 == 0 and (w >> 11) & 31 == reg and w & 63 not in (8, 9): return None
        p -= 4
    return None

def trace_int_in_f(word, a, reg, lo):
    """cvt.s.w source: an FPU register holding an integer, normally from mtc1 of a GPR"""
    p = a - 4
    while p >= lo and a - p <= 4 * TRACE:
        w = word(p)
        if w >> 26 == 0x11 and (w >> 21) & 31 == 4 and (w >> 11) & 31 == reg:
            r = trace_g(word, p, (w >> 16) & 31, lo)
            return r[1:] if r[0] == 'int' else ('int32', 'gpr')
        p -= 4
    return ('?', '')

def trace_g(word, a, reg, lo, float_bits=False):
    """origin of GPR reg before a: an immediate (lui/ori/addiu from r0), a load, or unknown"""
    p = a - 4; val = None
    while p >= lo and a - p <= 4 * TRACE:
        w = word(p); op = w >> 26; rt = (w >> 16) & 31; rs = (w >> 21) & 31
        if op == 0x0F and rt == reg:                                          # lui
            v = ((w & 0xFFFF) << 16) | (val or 0)
            return ('const', v) if float_bits else ('int', 'imm', v)
        if op == 0x0D and rt == reg and rs == reg: val = w & 0xFFFF; p -= 4; continue    # ori reg, reg, imm (with a lui above)
        if op in (0x09, 0x0D) and rt == reg and rs == 0:
            v = w & 0xFFFF
            if op == 0x09 and v & 0x8000: v -= 0x10000
            return ('const', v & 0xFFFFFFFF) if float_bits else ('int', 'imm', v)
        if op in (0x20, 0x24, 0x21, 0x25, 0x23) and rt == reg:
            k = {0x20: 'lb', 0x24: 'lbu', 0x21: 'lh', 0x25: 'lhu', 0x23: 'lw'}[op]
            return ('float', 'gpr load') if float_bits else ('int', k, None)
        if (op == 0 and (w >> 11) & 31 == reg and w & 63 not in (8, 9)) or (op in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0E, 0x19) and rt == reg):
            return ('float', 'gpr op') if float_bits else ('int', 'arith', None)
        if op in (0x02, 0x03) or (op == 0 and (w & 63) in (8, 9)): break
        p -= 4
    return ('float', 'gpr ?') if float_bits else ('int', '?', None)

def fmt(o):
    if o[0] == 'const': return 'const 0x%08X (%g)' % (o[1], fval(o[1]))
    if o[0] == 'int':
        k = o[1]
        if k == 'imm': return 'int imm %d' % o[2]
        return 'int(%s)' % k
    return 'float(%s)' % o[1]

sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
from eetable import DIVBITS

def bound(o):
    """number of values the operand can take, or None (unbounded / unknown)"""
    if o[0] == 'const': return 1
    if o[0] == 'int':
        if o[1] == 'imm': return 1
        if o[1] in INTRANGE: lo, hi = INTRANGE[o[1]]; return hi - lo + 1
    return None

def main(argv):
    out = None; every = '--all' in argv
    if '--tsv' in argv: out = argv[argv.index('--tsv') + 1]
    word = load_elf(); nm = names()
    labels = json.load(open(os.path.join(R, 'build/labels.json')))
    starts = sorted(int(a, 16) for a in labels)
    rows = []
    for a, k, lhs, rhs in sites(word):
        f = starts[bisect.bisect_right(starts, a) - 1]
        name = nm.get(f, 'FUN_%08x' % f); kind = labels.get('0x%x' % f, '?')
        sub = next((p for p in GAMEPLAY if name.startswith(p)), None)
        cls = 'gameplay' if sub else ('lib' if kind == 'lib' else 'unclassified' if name.startswith('FUN_') else 'rendering')
        ops = [trace_f(word, a, r, f) for _, r in lhs + rhs] if k in ('div.s', 'sqrt.s', 'rsqrt.s') else []
        nb = 1
        for o in ops:
            b = bound(o); nb = None if b is None or nb is None else nb * b
        if k.startswith('v'): nb = None
        src = SOURCE.get(a)
        if src and nb is None: nb = src[0] * (bound(ops[1]) or 0) or None
        cov = 'finite %d' % nb if nb else 'model'
        if k == 'div.s' and ops[1][0] == 'const' and ops[1][1] & 0x7FFFFF == 0: cov = 'exact (divisor a power of two)'
        elif k == 'div.s' and ops[1][0] == 'const' and ops[1][1] in DIVBITS and nb: cov += ', float table group div'
        if src: cov += ' (dividend from the source: %s)' % src[1]
        rows.append(('0x%06X' % a, k, name, '0x%06X' % f, cls, ' / '.join(fmt(o) for o in ops) if ops else 'vf (VU0)', cov))
    sel = [r for r in rows if every or r[4] in ('gameplay', 'unclassified')]
    for r in sel: print('\t'.join(r))
    c = {}
    for r in rows: c[(r[4], r[6].split()[0])] = c.get((r[4], r[6].split()[0]), 0) + 1
    print('# %d sites: %s' % (len(rows), ', '.join('%s %s %d' % (a, b, n) for (a, b), n in sorted(c.items()))))
    if out:
        with open(out, 'w') as f:
            f.write('# scripts/fdivcensus.py: divider/sqrt sites of the original code. site, op, function, function address, class,\n'
                    '# operands (fs / ft, traced in the function), coverage (finite N: N operand combinations, and the float table group\n'
                    '# holding them; exact: a power-of-two divisor; model: ee.py\'s rules, counted by PORT_EEFLOAT_MISS where at risk)\n')
            for r in rows: f.write('\t'.join(r) + '\n')
    return 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
