"""Unit test of ee.py's VU0 macro-mode model (docs/PORT.md 'VU0 macro mode'): every rule of ee.VU_EDGE is hit on purpose and the
result bits checked, and the instruction forms the 9 libvu0 functions use are decoded from words of the original code.
Usage: python3 -I scripts/mipsdiff/vu0_test.py   (exit 0 = all pass)"""
import os, struct, sys
os.environ['EEFLOAT_ROLLS'] = 'none'; os.environ['EEFLOAT_TABLE'] = 'none'   # the model's rules alone (the float table is eefloat_test.py's)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ee

def f(x): return struct.unpack('<I', struct.pack('<f', x))[0]
bad = 0
def check(name, got, want, edges=(), m=None):
    global bad
    e = set(m.vu_edge) if m is not None else set()
    ok = got == want and set(edges) <= e
    if not ok: bad += 1
    print('%s %-44s got %s want %s%s' % ('PASS' if ok else 'FAIL', name, hex(got) if isinstance(got, int) else got,
          hex(want) if isinstance(want, int) else want, '' if set(edges) <= e else '  edges %s, expected %s' % (sorted(e), sorted(edges))))

def M(): return ee.EE(bytearray(0x1000), bytearray(ee.SPR_SIZE))

# arithmetic rules (ee.VU_EDGE)
# hardware adder (addq, 2026-12-28): 1.5*2^-24 keeps one guard bit (2^-24), so the sum is an exact tie: no rz_ne_rn edge any more
m = M(); check('1 + 1.5*2^-24 rounds toward zero', m._vadd(f(1.0), f(1.5 * 2 ** -24), 0), f(1.0), ['addsub_align'], m)
m = M(); check('1 + 2^-24 (a tie, even): no rz/rn edge', m._vadd(f(1.0), f(2 ** -24), 0), f(1.0), [], m)
check('  ... and rz_ne_rn not counted', 'rz_ne_rn' in m.vu_edge, False)
m = M(); check('Fmax-ish * 4 saturates at 0x7FFFFFFF', m._vmul(0x7F7FFFFF, f(4.0)), 0x7FFFFFFF, ['overflow'], m)
m = M(); check('-1.5*2^127 * 2 keeps exponent 255', m._vmul(0xFF400000, f(2.0)), 0xFFC00000, ['exp255_out'], m)
m = M(); check('2^128 (0x7F800000) * 0.5 = 2^127', m._vmul(0x7F800000, f(0.5)), 0x7F000000, ['exp255_in'], m)
m = M(); check('denormal operand reads as zero', m._vadd(0x00000001, f(1.0), 0), f(1.0), ['denormal_in'], m)
m = M(); check('2^-126 * 0.5 flushes to +0', m._vmul(0x00800000, f(0.5)), 0, ['denormal_out'], m)
m = M(); check('-2^-126 * 0.5 flushes to -0', m._vmul(0x80800000, f(0.5)), 0x80000000, ['denormal_out'], m)
m = M(); check('1 - 1 = +0', m._vadd(f(1.0), f(1.0), 1), 0, ['zero_sign'], m)
m = M(); check('-0 + -0 = -0', m._vadd(0x80000000, 0x80000000, 0), 0x80000000, ['zero_sign'], m)
m = M(); check('-0 - +0 = -0', m._vadd(0x80000000, 0, 1), 0x80000000, ['zero_sign'], m)
m = M(); check('-1 * 0 = -0', m._vmul(f(-1.0), 0), 0x80000000, [], m)
a = f(1 + 2 ** -12)
m = M(); check('madd: -1 + a*a rounds the product first', m._vmadd(f(-1.0), a, a, 0), f(2 ** -11), ['madd_fused'], m)
m = M(); check('msub: 1 - 2*3 = -5', m._vmadd(f(1.0), f(2.0), f(3.0), 1), f(-5.0), [], m)

# instruction forms (words from the original code: 0x103418, 0x103CC0, 0x103D18)
def run(m, *ws):
    for w in ws: m.cop2(0, w)()
m = M(); m.vf[4] = [f(1), f(2), f(3), f(4)]; m.vf[5] = [f(5), f(6), f(7), f(8)]; m.vf[6] = [f(9), f(10), f(11), f(12)]
m.vf[7] = [f(13), f(14), f(15), f(16)]; m.vf[8] = [f(1), f(0.5), f(0.25), f(2)]
run(m, 0x4be821bc, 0x4be828bd, 0x4be830be, 0x4be83a4b)    # vmulax / vmadday / vmaddaz .xyzw ACC, vmaddw.xyzw vf9
check('vmula/vmadda/vmaddw matrix row', m.vf[9], [f(1 + 2.5 + 2.25 + 26), f(2 + 3 + 2.5 + 28), f(3 + 3.5 + 2.75 + 30), f(4 + 4 + 3 + 32)])
m = M(); run(m, 0x4be0012c, 0x4a202128)                    # vsub.xyzw vf4 = vf0 - vf0; vadd.w vf4w += vf0w
check('vsub vf0 - vf0, vadd.w: (0, 0, 0, 1)', m.vf[4], [0, 0, 0, f(1.0)])
m.vf[4] = [1, 2, 3, 4]; run(m, 0x4be5233d)                  # vmr32.xyzw vf5, vf4
check('vmr32 rotates (y, z, w, x)', m.vf[5], [2, 3, 4, 1])
m.vf[6] = [9, 9, 9, 9]; run(m, 0x4a26333d)                  # vmr32.w vf6w, vf6w (0x103D18): only w, from x
check('vmr32.w: w from x, the rest kept', m.vf[6], [9, 9, 9, 9])
m.vf[6] = [7, 8, 9, 10]; run(m, 0x4a26333d)
check('vmr32.w vf6 (7, 8, 9, 10)', m.vf[6], [7, 8, 9, 7])
m.vf[5] = [5, 6, 7, 8]; m.vf[6] = [0, 0, 0, 0]; run(m, 0x4be62b3c)   # vmove.xyzw vf6, vf5
check('vmove raw bits', m.vf[6], [5, 6, 7, 8])
m = M(); m.vf[7] = [0, 0, 0, f(-4.0)]; run(m, 0x4b8703bd)   # vsqrt Q, vf7w
check('vsqrt(-4) = 2 (sqrt of |x|)', m.vq, f(2.0), ['sqrt_negative'], m)
try: run(m, 0x4b0001e0); check('Q read before vwaitq raises Unsupported', 'no', 'raised')
except ee.Unsupported: check('Q read before vwaitq raises Unsupported', 'raised', 'raised')
run(m, 0x4a0003bf, 0x4b0001e0)                             # vwaitq; vaddq.x vf7x = vf0x + Q
check('vwaitq then vaddq.x', m.vf[7], [f(2.0), 0, 0, f(-4.0)])
m = M(); m.vf[4] = [f(3.0), 0, 0, 0]; m.vf[6] = [f(2.0), 0, 0, 0]; run(m, 0x4b0631aa)   # vmul.x vf6x = vf6x * vf6x
check('vmul.x', m.vf[6], [f(4.0), 0, 0, 0])
m = M(); m.vf[6] = [f(5.0), 0, 0, 0]; run(m, 0x4b060100)    # vaddx.x vf4x = vf0x + vf6x
check('vaddx.x broadcast', m.vf[4][0], f(5.0))
m = M(); m.vf[4] = [f(2.0)] * 4; run(m, 0x4ae02118)         # vmulx.yzw vf4yzw *= vf0x (= 0): x kept
check('vmulx.yzw: masked lane x kept', m.vf[4], [f(2.0), 0, 0, 0])
m = M(); m.gpr[8] = f(1.5); run(m, 0x48a83000)              # qmtc2 t0, vf6
check('qmtc2', m.vf[6], [f(1.5), 0, 0, 0])
m = M(); run(m, 0x4be9033c)                                # vmove.xyzw vf9, vf0
check('VF0 reads (0, 0, 0, 1)', m.vf[9], [0, 0, 0, f(1.0)])
try: m.cop2(0, 0x4be0012b)(); check('unmodelled op raises (vmax)', 'no', 'raised')
except ee.Unsupported: check('unmodelled op raises (vmax)', 'raised', 'raised')
try: m.cop2(0, 0x48420000); check('cfc2 raises', 'no', 'raised')
except ee.Unsupported: check('cfc2 raises', 'raised', 'raised')
# hardware run v2 (2026-12-28): VSQRT flags, the MADD product's sticky flags, the FPU multiplier and divider rules
m = M(); m.vf[7] = [0, 0, 0, f(-4.0)]; run(m, 0x4b8703bd)
check('vsqrt(-4) sets I and IS', m.vstatus & 0xFFF, 0x410)
m = M(); m.vf[7] = [0, 0, 0, 0x80000000]; run(m, 0x4b8703bd)
check('vsqrt(-0) = 0 and sets I and IS', (m.vq, m.vstatus & 0xFFF), (0, 0x410))
m = M(); m.vf[7] = [0, 0, 0, f(2.0)]; run(m, 0x4b8703bd)
check('vsqrt(2) inexact: sqrt_round', m.vq, 0x3FB504F3, ['sqrt_round'], m)
m = M(); m.vacc = [f(3.0), 0, 0, 0]; m.vf[6] = [0, 0, 0, 0]; run(m, 0x4b0631a9)   # vmadd.x vf6x = ACC.x + vf6x * vf6x
check('vmadd: zero product sets ZS, result 3 clears Z', (m.vf[6][0], m.vstatus & 0xFFF), (f(3.0), 0x040))
def fpu(m, fn, fd, fs, ft): m.cop1(0, 0, 16, ft, fs, fd, fn, 0)()
m = M(); m.fpr[1] = f(1.0); m.fpr[2] = 0x4db7b523; fpu(m, 2, 0, 1, 2)
check('mul.s 1.0 * x (ft not a power of two): mul_low', m.fpr[0], 0x4db7b523, ['mul_low'], m)
m = M(); m.fpr[1] = 0x4db7b523; m.fpr[2] = f(1.0); fpu(m, 2, 0, 1, 2)
check('mul.s x * 1.0: no mul_low', 'mul_low' in m.vu_edge, False)
m = M(); m.fpr[1] = f(60.0); m.fpr[2] = f(100.0); fpu(m, 3, 0, 1, 2)
check('div.s 60 / 100 inexact: div_round', m.fpr[0], 0x3F199999, ['div_round'], m)
m = M(); m.fpr[1] = f(75.0); m.fpr[2] = f(100.0); fpu(m, 3, 0, 1, 2)
check('div.s 75 / 100 exact: no div_round', (m.fpr[0], 'div_round' in m.vu_edge), (f(0.75), False))
m = M(); m.fpr[2] = f(9.0); fpu(m, 4, 0, 0, 2)
check('sqrt.s 9 exact: no sqrt_round', (m.fpr[0], 'sqrt_round' in m.vu_edge), (f(3.0), False))
check('gate level is one of None/pcsx2/hardware', ee.VU0_VALIDATED in ee.VU0_LEVELS, True)
check('validated rules are VU_EDGE rules', set(ee.VU0_VALIDATED_RULES) <= set(ee.VU_EDGE), True)
print('ALL PASS' if not bad else '%d FAILED' % bad)
sys.exit(1 if bad else 0)
