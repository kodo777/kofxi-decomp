#!/usr/bin/env python3
"""port/ps2rt/eefloat.c against scripts/mipsdiff/ee.py, operation by operation (docs/PORT.md 'Exact floats').

    python3 -I scripts/eefloat_test.py [N]      N operand pairs per operation (default 200000); exit 0 all equal, 1 a difference

Builds eefloat.c as a host shared library (integer code: the same results as the port's 32-bit build) into build/eefloat/ and
calls the __ee_ functions through ctypes on random bits, edge exponents (0, 1, 254, 255), close pairs (cancellation), integers
and special values; ee.py's FPU semantics are the reference (fadd, q2f of the exact product/quotient, fsqrt, cvt.w.s, c.lt.s).
"""
import ctypes, os, random, subprocess, sys
from fractions import Fraction
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
import ee

def build():
    os.makedirs('build/eefloat', exist_ok=True)
    so = 'build/eefloat/eefloat.so'
    if not os.path.exists(so) or os.path.getmtime(so) < max(os.path.getmtime('port/ps2rt/eefloat.c'), os.path.getmtime(__file__)):
        open('build/eefloat/frames.c', 'w').write('unsigned port_frames;\n')   # the port's frame counter (the op log's frames)
        subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', so, 'port/ps2rt/eefloat.c', 'build/eefloat/frames.c', '-lm'], check=True)
    return ctypes.CDLL(os.path.abspath(so))

def operands(rng, n):
    edge = [0, 1, 2, 126, 127, 128, 150, 151, 152, 253, 254, 255]
    sp = [0, 0x80000000, 0x00000001, 0x807FFFFF, 0x00800000, 0x80800000, 0x7F7FFFFF, 0x7F800000, 0x7FFFFFFF, 0xFFFFFFFF,
          0x3F800000, 0xBF800000, 0x4F000000, 0xCF000000, 0x4EFFFFFF, 0x5F000000]
    for i in range(n):
        k = i % 6
        if k == 0: a, b = rng.getrandbits(32), rng.getrandbits(32)
        elif k == 1:
            a = rng.getrandbits(32); e = (a >> 23) & 0xFF
            b = (a & 0x807FFFFF) ^ (rng.getrandbits(1) << 31) | (max(0, min(255, e + rng.randint(-26, 26))) << 23)
            b ^= rng.getrandbits(rng.choice((1, 3, 8, 23)))
        elif k == 2: a = rng.getrandbits(32) & 0x807FFFFF | rng.choice(edge) << 23; b = rng.getrandbits(32) & 0x807FFFFF | rng.choice(edge) << 23
        elif k == 3: a, b = rng.choice(sp), rng.getrandbits(32)
        elif k == 4: a, b = rng.getrandbits(32), rng.choice(sp)
        else: a = rng.getrandbits(32) & 0x807FFFFF | rng.randint(100, 160) << 23; b = rng.getrandbits(32) & 0x807FFFFF | rng.randint(100, 160) << 23
        yield a & 0xFFFFFFFF, b & 0xFFFFFFFF

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 200000
    L = build(); u32 = ctypes.c_uint32; i32 = ctypes.c_int32
    for nm in ('addsf3', 'subsf3', 'mulsf3', 'divsf3'):
        f = getattr(L, '__ee_' + nm); f.argtypes = [u32, u32]; f.restype = u32
    for nm in ('ltsf2', 'eqsf2'):
        f = getattr(L, '__ee_' + nm); f.argtypes = [u32, u32]; f.restype = ctypes.c_int
    L.__ee_sqrtf.argtypes = [u32]; L.__ee_sqrtf.restype = u32
    L.__ee_fixsfsi.argtypes = [u32]; L.__ee_fixsfsi.restype = i32
    L.__ee_floatsisf.argtypes = [i32]; L.__ee_floatsisf.restype = u32
    def mul(a, b): return ee.q2f(ee.f2q(a) * ee.f2q(b), (a ^ b) >> 31)
    def div(a, b):
        neg = (a ^ b) >> 31
        if ee.f2q(b) == 0: return (0x80000000 if neg else 0) | ee.FLT_MAX
        return ee.q2f(ee.f2q(a) / ee.f2q(b), neg)
    def cvtw(a):
        t = int(ee.f2q(a)) if ee.f2q(a) >= 0 else -int(-ee.f2q(a))
        return 0x7FFFFFFF if t > 0x7FFFFFFF else -0x80000000 if t < -0x80000000 else t
    ops = [('add', L.__ee_addsf3, lambda a, b: ee.fadd(a, b)), ('sub', L.__ee_subsf3, lambda a, b: ee.fadd(a, b, True)),
           ('mul', L.__ee_mulsf3, mul), ('div', L.__ee_divsf3, div),
           ('lt', lambda a, b: L.__ee_ltsf2(a, b) < 0, lambda a, b: ee.f2q(a) < ee.f2q(b)),
           ('eq', lambda a, b: L.__ee_eqsf2(a, b) == 0, lambda a, b: ee.f2q(a) == ee.f2q(b)),
           ('sqrt', lambda a, b: L.__ee_sqrtf(a), lambda a, b: ee.fsqrt(a)),
           ('cvt.w.s', lambda a, b: L.__ee_fixsfsi(a), lambda a, b: cvtw(a)),
           ('cvt.s.w', lambda a, b: L.__ee_floatsisf(a - (1 << 32) if a >> 31 else a), lambda a, b: ee.q2f(Fraction(a - (1 << 32) if a >> 31 else a)))]
    bad = 0
    for name, c, py in ops:
        rng = random.Random(name); diff = 0; first = None
        for a, b in operands(rng, n):
            x, y = c(a, b), py(a, b)
            if x != y:
                diff += 1
                if first is None: first = (a, b, x, y)
        print('%-8s %d pairs, %d differ%s' % (name, n, diff, '' if not first else ' (first: %08X %08X -> %s, ee.py %s)' % (first[0], first[1], first[2], first[3])))
        bad += diff
    print('eefloat: %s' % ('ALL EQUAL' if not bad else 'DIFFERENCES'))
    return 1 if bad else 0

sys.exit(main())
