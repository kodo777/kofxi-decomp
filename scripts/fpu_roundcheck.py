"""Rounding check for `(int)(K * rand_unitFloat())` (docs/FLOAT-AUDIT.md). For every RNG output n in [0, 1e6), x as the PS2 computes
it: n % 1e6 -> float (exact), then the soft-double divide and narrowing. The game's fp-bit library rounds both toward zero (pack_d and
pack_f at 0x122598 / 0x122380 drop the guard bits; checked against PCSX2 on 5 captures, 2026-12-13). Then K * x on the EE FPU (toward
zero), truncated to int. Compared with two hosts, counting the n that give a different int:
  RN host    round to nearest everywhere (a naive PC port)
  old rule   single float toward zero, soft double to nearest (the port rule up to 2026-12-13, which assumed IEEE soft double)
A host that rounds toward zero everywhere equals the PS2 by construction here (the product and both helpers are correctly rounded RZ).
Usage: python3 -I scripts/fpu_roundcheck.py K [K...]  (~10 s per K)"""
import struct, sys
from fractions import Fraction
def f32_rn(v): return struct.unpack('<f', struct.pack('<f', v))[0]
def f32_rz(exact):
    """exact (a non-negative Fraction) rounded toward zero to float32"""
    v = f32_rn(float(exact))
    while Fraction(v) > exact:
        b = struct.unpack('<I', struct.pack('<f', v))[0]; v = struct.unpack('<f', struct.pack('<I', b - 1))[0]
    return v
Ks = [float(k) for k in sys.argv[1:]] or [2.0, 5.0, 9.0, 11.0, 16.0, 20.0, 30.0, 48.0, 255.0, 256.0]
x_ps2 = [f32_rz(Fraction(n, 1000000)) for n in range(1000000)]
x_rn = [f32_rn(n / 1000000.0) for n in range(1000000)]
for K in Ks:
    k = Fraction(f32_rn(K)); naive, old = [], []
    for n in range(1000000):
        ps2 = int(f32_rz(k * Fraction(x_ps2[n])))
        a = int(f32_rn(float(k * Fraction(x_rn[n]))))
        b = int(f32_rz(k * Fraction(x_rn[n])))
        if a != ps2: naive.append((n, a, ps2))
        if b != ps2: old.append((n, b, ps2))
    eg = lambda d: (' (e.g. n=%d: %d, PS2 %d)' % d[0]) if d else ''
    print('K=%-5g RN host %6d%-30s old rule %6d%s' % (K, len(naive), eg(naive), len(old), eg(old)))
