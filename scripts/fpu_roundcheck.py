"""Rounding check for `(int)(K * rand_unitFloat())` (docs/FLOAT-AUDIT.md): for every RNG output n in [0, 1e6), x as the PS2 computes it
(n % 1e6 -> float, soft-double divide and narrowing, both round-to-nearest), then K * x rounded to nearest (an IEEE host) and toward
zero (the EE FPU), truncated: prints how many n give a different int. Usage: python3 -I scripts/fpu_roundcheck.py K [K...]  (~5 s per K)"""
import struct, math, sys
from fractions import Fraction
def f32_rn(v): return struct.unpack('<f', struct.pack('<f', v))[0]
def f32_rz(exact):   # exact: Fraction or float product; round toward zero to float32
    v = f32_rn(float(exact))
    if abs(Fraction(v)) > abs(Fraction(exact)): v = math.nextafter(v, 0.0); v = f32_rn(v) if abs(v) > 0 else v
    # step down by one float32 ulp if rounding to nearest went away from zero
    if abs(Fraction(v)) > abs(Fraction(exact)):
        b = struct.unpack('<I', struct.pack('<f', v))[0]; v = struct.unpack('<f', struct.pack('<I', b - 1))[0]
    return v
def f32_rz2(exact):
    v = f32_rn(float(exact))
    if abs(Fraction(v)) > abs(Fraction(exact)):
        b = struct.unpack('<I', struct.pack('<f', v))[0]; v = struct.unpack('<f', struct.pack('<I', b - 1))[0]
    return v
Ks = [float(k) for k in sys.argv[1:]] or [9.0, 11.0, 20.0, 30.0, 255.0, 5.0, 48.0, 6.0, 3.0]
xs = [f32_rn(n / 1000000.0) for n in range(1000000)]
for K in Ks:
    k = Fraction(f32_rn(K)); diff = []
    for n, x in enumerate(xs):
        ex = k * Fraction(x)
        a, b = int(f32_rn(float(ex))), int(f32_rz2(ex))
        if a != b: diff.append((n, a, b))
    print('K=%-6g %6d of 1000000 RNG outputs give a different int (RN vs RZ)%s' % (K, len(diff), (': e.g. n=%d RN %d RZ %d' % diff[0]) if diff else ''))
