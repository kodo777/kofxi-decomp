#!/usr/bin/env python3
"""port/ps2rt/eefloat.c against scripts/mipsdiff/ee.py, operation by operation (docs/PORT.md 'Exact floats').

    python3 -I scripts/eefloat_test.py [N]      N operand pairs per operation (default 200000); exit 0 all equal, 1 a difference

Builds eefloat.c as a host shared library (integer code: the same results as the port's 32-bit build) into build/eefloat/ and
calls the __ee_ functions through ctypes on random bits, edge exponents (0, 1, 254, 255), close pairs (cancellation), integers
and special values; ee.py's FPU semantics are the reference (fadd, q2f of the exact product/quotient, fsqrt, cvt.w.s, c.lt.s).
Then the float table (docs/PORT.md 'Float table'): eefloat.c built with a synthetic table of random codes, its lookups against
scripts/mipsdiff/eetable.py's on every group's operands and their neighbours, and its at-risk count (PORT_EEFLOAT_MISS) against
ee.py's div_round / mul_low / sqrt_round on operations outside the table.
"""
import ctypes, os, random, subprocess, sys
from fractions import Fraction
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts', 'mipsdiff'))
import ee

def build(inc=None, so='build/eefloat/eefloat.so'):
    """eefloat.c as a host library: without a table (the model alone), or with the generated table include inc"""
    os.makedirs('build/eefloat', exist_ok=True)
    deps = ['port/ps2rt/eefloat.c', __file__] + ([inc] if inc else [])
    if not os.path.exists(so) or os.path.getmtime(so) < max(os.path.getmtime(d) for d in deps):
        open('build/eefloat/frames.c', 'w').write('unsigned port_frames;\n')   # the port's frame counter (the op log's frames)
        subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-o', so, 'port/ps2rt/eefloat.c', 'build/eefloat/frames.c', '-lm']
                       + (['-DEEFLOAT_TABLE_INC="%s"' % os.path.abspath(inc)] if inc else []), check=True)
    return ctypes.CDLL(os.path.abspath(so))

def synthetic_table(path):
    """a table of random codes (every code; exceptions 2-4 ulp from the model, as a measurement's would be): tests the lookups,
    not the hardware"""
    import eetable as T
    rng = random.Random(20261228); lines = []
    for g, n in T.SIZES:
        b = bytearray(rng.choice((0, 0, 1, 2, 4, 6, 8, 9, 0x40, 0xC0)) for _ in range((n + 3) // 4))
        for off in range(0, len(b), 64): lines.append('%s %d %s\n' % (g, off, b[off:off + 64].hex()))
    open(path, 'w').write('# synthetic float table (scripts/eefloat_test.py): random codes, never a measurement\nresult synthetic\n' + ''.join(lines))
    t = T.Table(path)
    for g, n in T.SIZES:        # in group order: an entry's model depends only on earlier groups
        for i in range(n):
            if t.code(g, i) == 3:
                m = t.model(g, i); t.exc[(g, i)] = (m & 0x80000000) | ((m & 0x7FFFFFFF) + rng.choice((-1, 1)) * rng.randint(2, 4)) & 0x7FFFFFFF
    with open(path, 'a') as o:
        for (g, i), v in sorted(t.exc.items()): o.write('exc %s %d %08X\n' % (g, i, v))
    return T.Table(path)

def table_test(n):
    """the C lookups (port/ps2rt/eefloat.c) against eetable.py's on a synthetic table: every group's operands, their neighbours
    one ulp away and -0, then the at-risk counting against ee.py's rules on ops outside the table"""
    import eetable as T
    tp = 'build/eefloat/test_table.txt'; inc = 'build/eefloat/test_table.inc'
    if not os.path.exists(tp) or os.path.getmtime(tp) < os.path.getmtime(__file__): synthetic_table(tp)
    # a synthetic roll record: fs = n exceptions (the port's list) and fs = x ones (ee.py only), bits one below the model
    rp = os.path.abspath('build/eefloat/test_rolls.txt'); rr = random.Random('rolls'); rex = []
    for k in range(300):
        rn, r = rr.randrange(1, T.ROLL_N + 1), rr.randrange(1000000)
        rex.append(('fs=n' if k % 3 else 'fs=x', rn, r))
    with open(rp, 'w') as o:
        o.write('# synthetic roll record (scripts/eefloat_test.py)\nresult synthetic X Y Z %d 0 0 0\nexclist %d\n' % (T.ROLL_N, len(set(rex))))
        for order, rn, r in sorted(set(rex)):
            m = T.model_mul(T.cvt(rn), T.model_div(T.cvt(r), T.RAND_DIV)) if order == 'fs=n' else T.model_mul(T.model_div(T.cvt(r), T.RAND_DIV), T.cvt(rn))
            o.write('exc %d %d %s %08X\n' % (rn, r, order, (m - 1) & 0xFFFFFFFF if m else 0x00000001))
    os.environ['EEFLOAT_ROLLS'] = rp; T._RL.clear()
    subprocess.run([sys.executable, '-I', 'scripts/eefloat_table_c.py', inc, tp], check=True)
    os.environ['PORT_EEFLOAT_MISS'] = os.path.abspath('build/eefloat/test_miss.txt')
    L = build(inc, 'build/eefloat/eefloat-table.so'); u32 = ctypes.c_uint32
    for nm in ('mulsf3', 'divsf3'): f = getattr(L, '__ee_' + nm); f.argtypes = [u32, u32]; f.restype = u32
    L.__ee_sqrtf.argtypes = [u32]; L.__ee_sqrtf.restype = u32; L.__ee_miss_count.restype = ctypes.c_ulonglong
    t = T.Table(tp); rng = random.Random('table')
    def mul(a, b):      # eefloat.c: the call's order, then reversed (gcc may swap the original's fs, ft)
        r = t.lookup_mul(a, b)
        if r is None: r = t.lookup_mul(b, a)
        return T.model_mul(a, b) if r is None else r
    def tmul(a, b): return t.lookup_mul(a, b) if t.lookup_mul(a, b) is not None else t.lookup_mul(b, a)
    def div(a, b): r = t.lookup_div(a, b); return T.model_div(a, b) if r is None else r
    cases = []
    for di, d in enumerate(T.DIVS):
        for _ in range(n): cases.append(('div', T.cvt(rng.randrange(T.N_LO, T.N_HI)), T.F(float(d))))
        cases += [('div', T.cvt(T.N_LO), T.F(float(d))), ('div', T.cvt(T.N_HI - 1), T.F(float(d))), ('div', T.cvt(T.N_HI), T.F(float(d))), ('div', 0x80000000, T.F(float(d)))]
    for _ in range(n):
        cases.append(('mul', T.HUNDRED, t.div(rng.randrange(T.HP_LO, T.HP_HI), 1)))
        ci, ti = rng.randrange(T.NF), rng.randrange(T.NTS); cases.append(('mul', t.f_of(ci), t.div(T.TS_LO + ti, 0)))
        cases.append(('mul', rng.choice(T.G), t.fq(rng.randrange(T.NF), rng.randrange(T.NTS))))
        cases.append(('mul', t.div(rng.randrange(T.S0_HI), 0), T.cvt(rng.randrange(T.D_LO, T.D_HI))))
    cases += [('mul', b, a) for op, a, b in cases[::5] if op == 'mul']   # reversed operands (gcc's order)
    near = []
    for op, a, b in cases[::7]:
        near += [(op, a + 1, b), (op, a, b + 1), (op, a, b - 1), (op, a ^ 0x80000000, b)]
    cases += near
    bad = 0; hits = 0; first = None
    for op, a, b in cases:
        a &= 0xFFFFFFFF; b &= 0xFFFFFFFF
        x = (L.__ee_mulsf3 if op == 'mul' else L.__ee_divsf3)(a, b); y = (mul if op == 'mul' else div)(a, b)
        hits += (tmul(a, b) if op == 'mul' else t.lookup_div(a, b)) is not None
        if x != y:
            bad += 1; first = first or (op, a, b, x, y)
    print('table    %d lookups (%d in the table), %d differ%s' % (len(cases), hits, bad, '' if not first else ' (first: %s %08X %08X -> %08X, eetable.py %08X)' % first))
    # ee.py's FPU div.s / mul.s with the same table (EEFLOAT_TABLE): the instruction's result, and hw_table counted for a hit
    os.environ['EEFLOAT_TABLE'] = os.path.abspath(tp); T._T.clear(); E = ee.EE(bytearray(0x1000), bytearray(ee.SPR_SIZE)); d2 = 0
    for op, a, b in cases[::3]:
        a &= 0xFFFFFFFF; b &= 0xFFFFFFFF; E.fpr[1], E.fpr[2] = a, b; E.vu_edge.clear()
        E.cop1(0, 0, 16, 2, 1, 0, 2 if op == 'mul' else 3, 0)()
        hit = (t.lookup_mul(a, b) if op == 'mul' else t.lookup_div(a, b)) is not None
        want = (t.lookup_mul(a, b) if op == 'mul' else t.lookup_div(a, b))
        if want is None: want = T.model_mul(a, b) if op == 'mul' else T.model_div(a, b)
        if E.fpr[0] != want or bool(E.vu_edge.get('hw_table')) != hit: d2 += 1
    print('ee.py    %d FPU ops with the table, %d differ' % (len(cases[::3]), d2)); bad += d2
    os.environ['EEFLOAT_TABLE'] = 'none'; T._T.clear()
    if L.__ee_miss_count(1) != hits: print('table    the C counted %d table hits, eetable.py %d' % (L.__ee_miss_count(1), hits)); bad += 1
    # rolls: the C (unordered, the fs = n list) against eetable.Rolls; ee.py's instruction (ordered) against it
    RL = T.rolls(); d3 = 0; nr = 0
    for order, rn, r in sorted(set(rex)) + [('fs=n', rr.randrange(1, T.ROLL_N + 1), rr.randrange(1000000)) for _ in range(200)]:
        x = T.model_div(T.cvt(r), T.RAND_DIV); nn = T.cvt(rn)
        for a, b in ((nn, x), (x, nn)):
            if t.lookup_mul(a, b) is not None or t.lookup_mul(b, a) is not None: continue
            want = RL.lookup(a, b, ordered=False); want = mul(a, b) if want is None else want
            nr += 1; d3 += L.__ee_mulsf3(a, b) != want
            E.fpr[1], E.fpr[2] = a, b; E.vu_edge.clear(); E.cop1(0, 0, 16, 2, 1, 0, 2, 0)()
            w2 = RL.lookup(a, b); w2 = T.model_mul(a, b) if w2 is None else w2
            d3 += E.fpr[0] != w2 or bool(E.vu_edge.get('hw_roll')) != (RL.lookup(a, b) is not None)
    print('rolls    %d roll products (C unordered, ee.py ordered), %d differ' % (nr, d3)); bad += d3
    os.environ['EEFLOAT_ROLLS'] = 'none'; T._RL.clear()
    # at-risk counting outside the table: the C's miss count against ee.py's div_round / mul_low / sqrt_round
    E = ee.EE(bytearray(0x1000), bytearray(ee.SPR_SIZE)); diff = 0; first = None
    for k, (a, b) in enumerate(operands(random.Random('risk'), n * 8)):
        op = ('mul', 'div', 'sqrt')[k % 3]
        if op == 'mul' and tmul(a, b) is not None or op == 'div' and t.lookup_div(a, b) is not None: continue
        m0 = L.__ee_miss_count(0); E.vu_edge.clear()
        if op == 'mul': L.__ee_mulsf3(a, b); E._mulchk(a, b); E._mulchk(b, a); want = min(1, E.vu_edge.get('mul_low', 0))
        elif op == 'div':
            L.__ee_divsf3(a, b)
            if ee.f2q(b): E._divchk(ee.f2q(a) / ee.f2q(b), T.model_div(a, b))
            want = E.vu_edge.get('div_round', 0)
        else: L.__ee_sqrtf(a); E._sqrtchk(a, ee.fsqrt(a)); want = E.vu_edge.get('sqrt_round', 0)
        got = L.__ee_miss_count(0) - m0
        if got != want:
            diff += 1; first = first or (op, a, b, got, want)
    print('risk     %d ops outside the table, %d counted differently%s' % (n * 8, diff, '' if not first else ' (first: %s %08X %08X: C %d, ee.py %d)' % first))
    return bad + diff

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
    bad += table_test(max(200, n // 100))
    print('eefloat: %s' % ('ALL EQUAL' if not bad else 'DIFFERENCES'))
    return 1 if bad else 0

sys.exit(main())
