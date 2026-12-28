"""The float table (docs/PORT.md 'Float table'): hardware-measured results of the gameplay divisions and the products that use
them, for the operand sets scripts/fdivcensus.py shows are finite. ee.py and the port's port/ps2rt/eefloat.c look an
operation up here first and use their model (ee.py's rules) only outside the table; this module is the one definition of the
groups, used by scripts/hwfloat/gen.py (the harness cases), scripts/hwfloat/table.py (config/eefloat_table.txt from a hardware
result), ee.py and scripts/eefloat_table_c.py (the port's C copy).

Groups (entry order = measurement order = code order):
  div   (float)n / d for d in DIVS, n in [N_LO, N_HI): every integer-valued dividend of the constant divisors (damage, combo
        and parameter-loss rates / 100, health / 112, gauge colours / 255, camera / 896)
  hp    100.0f * q, q = div(h, 112), h in [HP_LO, HP_HI): actor_getHealthDamageScale (fs = 100, ft = q)
  p9    f * (float)d, f = div(s0, 100), s0 in [0, S0_HI), d in [D_LO, D_HI): actor_calcAttackParam9Loss, FUN_0018c600
  fq    f * q, f = 1.0 or div(c, 100) for c in NC (actor_getComboDamageScale), q = div(tsum, 100), tsum in [TS_LO, TS_HI):
        actor_calcAttackDamage (s0: a damage-table byte, s2 = -4..4)
  gfq   g * fq for g in G (actor_getHealthDamageScale's results)
A table entry is a 2-bit code against the model's result (ee.py's truncating division and multiplication): 0 the model's,
1 one higher in magnitude, 2 one lower, 3 listed in an `exc` line with the hardware's bits."""
import os, struct
from fractions import Fraction

R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PATH = os.path.join(R, 'config', 'eefloat_table.txt')

def F(x): return struct.unpack('<I', struct.pack('<f', x))[0]
DIVS = (100, 112, 255, 896)
N_LO, N_HI = -65536, 65536
HP_LO, HP_HI = -32768, 32768
S0_HI = 256
D_LO, D_HI = -1024, 1024
NC = tuple(100 - (k * 5 + 25) for k in range(1, 128))      # 70, 65, ..., -560
NCIDX = {c: i for i, c in enumerate(NC)}
TS_LO, TS_HI = -4, 260
G = (0x3F800000, 0x3F400000, 0x3F000000)                     # 1.0 (also the fall-through), 0.75, 0.5
ONE, HUNDRED = 0x3F800000, 0x42C80000
ROLL_N = 2048                                                # the roll check (gen.py troll_stub): multipliers 1..ROLL_N
S1_MAX = 1023                                                # the console's check of (int)(s1 * gfq), s1 = 1..S1_MAX
NF = 1 + len(NC); NTS = TS_HI - TS_LO
SIZES = (('div', len(DIVS) * (N_HI - N_LO)), ('hp', HP_HI - HP_LO), ('p9', S0_HI * (D_HI - D_LO)), ('fq', NF * NTS),
         ('gfq', NF * NTS * len(G)))
DIVBITS = {F(float(d)): i for i, d in enumerate(DIVS)}

def _ee():
    import ee
    return ee
def cvt(n): return _ee().q2f(Fraction(n))
def model_div(a, b):
    ee = _ee(); neg = (a ^ b) >> 31; qb = ee.f2q(b)
    if qb == 0: return (0x80000000 if neg else 0) | ee.FLT_MAX
    return ee.q2f(ee.f2q(a) / qb, neg)
def model_mul(a, b):
    ee = _ee(); return ee.q2f(ee.f2q(a) * ee.f2q(b), (a ^ b) >> 31)
def apply(model, code, exc):
    if code == 0: return model
    if code == 3: return exc
    m = model & 0x7FFFFFFF
    return (model & 0x80000000) | (((m + 1) if code == 1 else (m - 1)) & 0x7FFFFFFF)   # the magnitude +-1, the sign kept
def code_of(model, hw):
    if hw == model: return 0
    if (hw ^ model) >> 31 == 0 and (hw & 0x7FFFFFFF) == (model & 0x7FFFFFFF) + 1: return 1
    if (hw ^ model) >> 31 == 0 and (hw & 0x7FFFFFFF) == (model & 0x7FFFFFFF) - 1: return 2
    return 3

def integral(a, lo, hi):
    """the integer n with a == (float)n exactly, lo <= n < hi, else None"""
    e = (a >> 23) & 0xFF
    if e == 0: return 0 if a == 0 and lo <= 0 < hi else None      # (float)0 is +0; -0 and denormals are other operands
    if e == 0xFF or e < 127 or e > 127 + 23: return None
    m = (a & 0x7FFFFF) | 0x800000; sh = 150 - e
    if sh > 0 and m & ((1 << sh) - 1): return None
    n = m >> sh if sh >= 0 else m << -sh
    n = -n if a >> 31 else n
    return n if lo <= n < hi else None

class Table:
    """config/eefloat_table.txt loaded: codes per group, the exceptions, the result it came from"""
    def __init__(self, path=PATH):
        self.codes = {g: bytearray((n + 3) // 4) for g, n in SIZES}; self.exc = {}; self.source = None
        self.fill = {g: 0 for g, _ in SIZES}
        for l in open(path):
            p = l.split()
            if not p or p[0].startswith('#'): continue
            if p[0] == 'result': self.source = ' '.join(p[1:])
            elif p[0] in self.codes:
                off = int(p[1]); b = bytes.fromhex(p[2]); self.codes[p[0]][off:off + len(b)] = b; self.fill[p[0]] += len(b)
            elif p[0] == 'exc': self.exc[(p[1], int(p[2]))] = int(p[3], 16)
        for g, n in SIZES:
            if self.fill[g] != (n + 3) // 4: raise ValueError('%s: group %s has %d of %d bytes' % (path, g, self.fill[g], (n + 3) // 4))
        self._idx = None
    def code(self, g, i): return (self.codes[g][i >> 2] >> (2 * (i & 3))) & 3
    def model(self, g, i):
        """the model's result for entry i of group g (its operands from the earlier groups' table results)"""
        if g == 'div': di, j = divmod(i, N_HI - N_LO); return model_div(cvt(N_LO + j), F(float(DIVS[di])))
        if g == 'hp': return model_mul(HUNDRED, self.div(HP_LO + i, 1))
        if g == 'p9': s0, j = divmod(i, D_HI - D_LO); return model_mul(self.div(s0, 0), cvt(D_LO + j))
        if g == 'fq': ci, ti = divmod(i, NTS); return model_mul(self.f_of(ci), self.div(TS_LO + ti, 0))
        k, gi = divmod(i, len(G)); ci, ti = divmod(k, NTS); return model_mul(G[gi], self.fq(ci, ti))
    def hw(self, g, i, model): return apply(model, self.code(g, i), self.exc.get((g, i)))
    # ---- the measured operations, by their group indices
    def div(self, n, di): return self.hw('div', di * (N_HI - N_LO) + n - N_LO, model_div(cvt(n), F(float(DIVS[di]))))
    def f_of(self, ci): return ONE if ci == 0 else self.div(NC[ci - 1], 0)
    def fq(self, ci, ti):
        f, q = self.f_of(ci), self.div(TS_LO + ti, 0)
        return self.hw('fq', ci * NTS + ti, model_mul(f, q))
    # ---- lookups: the hardware result of a op b, or None (outside the table)
    def index(self):
        """operand maps, built once: measured quotient bits -> its integer (health / 112, s0 / 100, tsum / 100, combo factor)
        and fq result bits -> its first fq index; a value reached by two integers keeps the first (the same operation)"""
        if self._idx is None:
            hpq, s0q, qq, fq, ff = {}, {}, {}, {}, {ONE: 0}
            for h in range(HP_LO, HP_HI): hpq.setdefault(self.div(h, 1), h)
            for s0 in range(S0_HI): s0q.setdefault(self.div(s0, 0), s0)
            for t in range(TS_LO, TS_HI): qq.setdefault(self.div(t, 0), t - TS_LO)
            for ci in range(1, NF): ff.setdefault(self.f_of(ci), ci)
            for ci in range(NF):
                for ti in range(NTS): fq.setdefault(self.fq(ci, ti), ci * NTS + ti)
            self._idx = (hpq, s0q, qq, fq, ff)
        return self._idx
    def lookup_div(self, a, b):
        di = DIVBITS.get(b)
        if di is None: return None
        n = integral(a, N_LO, N_HI)
        return None if n is None else self.div(n, di)
    def lookup_mul(self, a, b):
        hpq, s0q, qq, fq, ff = self.index()
        if a == HUNDRED and b in hpq: return self.hw('hp', hpq[b] - HP_LO, model_mul(a, b))
        ci = ff.get(a)
        if ci is not None and b in qq: return self.hw('fq', ci * NTS + qq[b], model_mul(a, b))
        if a in G and b in fq: return self.hw('gfq', fq[b] * len(G) + G.index(a), model_mul(a, b))
        if a in s0q:
            d = integral(b, D_LO, D_HI)
            if d is not None: return self.hw('p9', s0q[a] * (D_HI - D_LO) + d - D_LO, model_mul(a, b))
        return None

# ---- rolls (docs/PORT.md 'Float table', 'Roll check'): the console's products n * x(r) that differ from the model where it
# matters, x(r) = rand_unitFloat's value (float)r / 1e6 truncated, n = 1..ROLL_N; config/eefloat_rolls.txt `exc` lines
ROLLS_PATH = os.path.join(R, 'config', 'eefloat_rolls.txt')
RAND_DIV = F(1000000.0)

def rand_r(x):
    """r with x == rand_unitFloat's value for r (0..999999), else None"""
    if x >> 31 or not x & 0x7F800000 and x: return None
    v = _ee().f2q(x) * 1000000
    r0 = v.numerator // v.denominator
    for r in (r0, r0 + 1, r0 - 1):
        if 0 <= r < 1000000 and model_div(cvt(r), RAND_DIV) == x: return r
    return None

class Rolls:
    def __init__(self, path):
        self.exc = {}; self.n_max = 0; self.source = None; self.listed = None
        for l in open(path):
            f = l.split()
            if not f or f[0].startswith('#'): continue
            if f[0] == 'result': self.source = f[1]; self.n_max = int(f[5])
            elif f[0] == 'exclist': self.listed = int(f[1])
            elif f[0] == 'exc': self.exc[(f[3], int(f[1]), int(f[2]))] = int(f[4], 16)
    def lookup(self, a, b, ordered=True):
        """the console's a * b for a roll (fs = a), or None. ordered=False (the port: gcc may swap fs, ft): the fs = n list for
        either order, as every roll product of the original takes fs = the multiplier"""
        for fs, ft, sw in ((a, b, False), (b, a, True)):
            if sw and ordered: break
            n = integral(fs, 1, self.n_max + 1)
            if n is not None:
                r = rand_r(ft)
                if r is not None: return self.exc.get(('fs=n', n, r))
        if ordered:
            n = integral(b, 1, self.n_max + 1)
            if n is not None:
                r = rand_r(a)
                if r is not None: return self.exc.get(('fs=x', n, r))
        return None

_RL = []
def rolls():
    """config/eefloat_rolls.txt's roll exceptions (Rolls), or None (no full console record: needs the exception list);
    EEFLOAT_ROLLS=path|none overrides"""
    if not _RL:
        p = os.environ.get('EEFLOAT_ROLLS', ROLLS_PATH); r = None
        if p != 'none' and os.path.exists(p):
            r = Rolls(p)
            if r.listed is None or r.listed != len(r.exc): r = None      # a record without the full exception list
        _RL.append(r)
    return _RL[0]

_T = []
def table():
    """the loaded config/eefloat_table.txt, or None when there is none (no hardware table run yet); EEFLOAT_TABLE=path overrides
    (tests), EEFLOAT_TABLE=none switches it off"""
    if not _T:
        p = os.environ.get('EEFLOAT_TABLE', PATH)
        _T.append(Table(p) if p != 'none' and os.path.exists(p) else None)
    return _T[0]
