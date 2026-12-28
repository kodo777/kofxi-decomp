/* EE-exact single-precision float operations for the port's exact-float game units (docs/PORT.md 'Exact floats').
   A unit built exact is compiled with -msoft-float, so gcc emits a libgcc call for every float operation (__addsf3, __mulsf3,
   __ltsf2, __fixsfsi, ...); port/Makefile renames those calls to the __ee_ functions here (objcopy --redefine-syms), and
   sqrtf to __ee_sqrtf (CodeWarrior inlines sqrtf as sqrt.s). Every function takes and returns float bits as integers: under
   -msoft-float a float is returned in eax and passed on the stack, which is what a uint32_t function compiled normally does.
   The semantics are scripts/mipsdiff/ee.py's, operation by operation (that model is checked against the SCPH-50000,
   docs/FLOAT-AUDIT.md section 5): denormal operands read as signed zero, exponent 255 an ordinary number, results truncated
   (toward zero), below 2^-126 flushed to a signed zero, at or above 2^129 saturated to +-0x7FFFFFFF; add/sub align the
   smaller operand keeping one guard bit (no sticky bit); x/0 is +-0x7FFFFFFF; sqrt takes |x|. Known limits: the hardware
   multiplier is sometimes one lower and the divider and sqrt one higher than this (no exact model: rules mul_low, op_vdiv);
   CodeWarrior's fused mula.s/madd.s are two calls here (same result except an overflowing product, rule madd_fused);
   double operations are not here (the units keep the port's native doubles: __adddf3 and the rest map to __nat_ wrappers).
   Integer code only: tests build it for the host and compare with ee.py (scripts/eefloat_test.py). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* PORT_EEFLOAT_LOG=FILE (measurement, docs/PORT.md 'Exact floats'): every __ee_ operation also computes the native result; at exit,
   one line per call site where they differed: the return address, the operation, the count, and the first and last frame */
extern unsigned port_frames;
static int lg = -1; static FILE *lgf;
#define NSITE 4096
static struct { void *ra; const char *op; unsigned n, first, last; } site[NSITE]; static unsigned nsite;
static void lg_dump(void)
{
    for (unsigned i = 0; i < nsite; i++) fprintf(lgf, "%p %s %u %u %u\n", site[i].ra, site[i].op, site[i].n, site[i].first, site[i].last);
    fclose(lgf);
}
static int lg_on(void)
{
    if (lg < 0) { const char *e = getenv("PORT_EEFLOAT_LOG"); lg = 0; if (e && (lgf = fopen(e, "w"))) { lg = 1; atexit(lg_dump); } }
    return lg;
}
static void lg_hit(void *ra, const char *op)
{
    unsigned i;
    for (i = 0; i < nsite; i++) if (site[i].ra == ra && site[i].op == op) break;
    if (i == nsite) { if (nsite == NSITE) return; nsite++; site[i].ra = ra; site[i].op = op; site[i].first = port_frames; }
    site[i].n++; site[i].last = port_frames;
}
#define CHECK(op, ee, nat) do { if (lg_on() && (ee) != (nat)) lg_hit(__builtin_return_address(0), op); } while (0)
static int nat_cmp(uint32_t a, uint32_t b);

#define FMAX 0x7FFFFFFFu
#define SGN  0x80000000u

static int top_bit64(uint64_t v) { int p = 63; while (!(v >> p)) p--; return p; }

/* sign | magnitude v * 2^e2 (v > 0), truncated, flushed and saturated as q2f does */
static uint32_t pack(uint32_t sign, uint64_t v, int e2)
{
    int p = top_bit64(v), e = p + e2;          /* 2^e <= value < 2^(e+1) */
    uint64_t m;
    if (e > 128) return sign | FMAX;
    if (e < -126) return sign;
    m = p >= 23 ? v >> (p - 23) : v << (23 - p);
    return sign | ((uint32_t)(e + 127) << 23) | ((uint32_t)m & 0x7FFFFFu);
}

static uint32_t ee_addsf3(uint32_t a, uint32_t b)
{
    uint32_t ea = (a >> 23) & 0xFF, eb = (b >> 23) & 0xFF, ma, mb, d;
    int64_t t; uint64_t small;
    if (!ea && !eb) return (a & b & SGN);      /* both (signed) zeros: -0 only for -0 + -0 */
    if (!ea) return b;
    if (!eb) return a;
    ma = (a & 0x7FFFFF) | 0x800000; mb = (b & 0x7FFFFF) | 0x800000;
    if (eb > ea || (eb == ea && mb > ma)) { uint32_t x = a; a = b; b = x; x = ea; ea = eb; eb = x; x = ma; ma = mb; mb = x; }
    d = ea - eb;
    small = d >= 40 ? 0 : ((uint64_t)mb << 1) >> d;
    t = (a >> 31 ? -(int64_t)((uint64_t)ma << 1) : (int64_t)((uint64_t)ma << 1)) + (b >> 31 ? -(int64_t)small : (int64_t)small);
    if (t == 0) return 0;
    return t < 0 ? pack(SGN, (uint64_t)-t, (int)ea - 151) : pack(0, (uint64_t)t, (int)ea - 151);
}


static uint32_t ee_mulsf3(uint32_t a, uint32_t b)
{
    uint32_t ea = (a >> 23) & 0xFF, eb = (b >> 23) & 0xFF, s = (a ^ b) & SGN;
    if (!ea || !eb) return s;
    return pack(s, (uint64_t)((a & 0x7FFFFF) | 0x800000) * ((b & 0x7FFFFF) | 0x800000), (int)ea + (int)eb - 300);
}

static uint32_t ee_divsf3(uint32_t a, uint32_t b)
{
    uint32_t ea = (a >> 23) & 0xFF, eb = (b >> 23) & 0xFF, s = (a ^ b) & SGN;
    if (!eb) return s | FMAX;                   /* x/0 and 0/0 */
    if (!ea) return s;
    /* floor(ma * 2^25 / mb) in [2^24, 2^26): the floor of the exact quotient's 26 bits, so truncating it again is exact */
    return pack(s, (((uint64_t)((a & 0x7FFFFF) | 0x800000)) << 25) / ((b & 0x7FFFFF) | 0x800000), (int)ea - (int)eb - 25);
}

static uint64_t isqrt64(uint64_t n)
{
    uint64_t r = 0, bit = 1ull << 62;
    while (bit > n) bit >>= 2;
    while (bit) { if (n >= r + bit) { n -= r + bit; r = (r >> 1) + bit; } else r >>= 1; bit >>= 2; }
    return r;
}

static uint32_t ee_sqrtf(uint32_t a)
{
    uint32_t ea = (a >> 23) & 0xFF;
    uint64_t m; int e2;
    if (!ea) return 0;
    m = (a & 0x7FFFFF) | 0x800000; e2 = (int)ea - 150;   /* |a| = m * 2^e2 */
    if (e2 & 1) { m <<= 1; e2--; }
    /* sqrt(m * 2^38) = sqrt(m) * 2^19 has >= 31 bits; floor of it, then pack truncates further: the exact truncation */
    return pack(0, isqrt64(m << 38), e2 / 2 - 19);
}

/* comparisons: denormals equal zero, -0 == +0, no unordered values */
static int64_t key(uint32_t a) { int64_t k = (a >> 23) & 0xFF ? (int64_t)(a & 0x7FFFFFFF) : 0; return a >> 31 ? -k : k; }
static int cmp(uint32_t a, uint32_t b) { int64_t x = key(a), y = key(b); return x < y ? -1 : x > y; }
int __ee_eqsf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c != 0; }
int __ee_nesf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c != 0; }
int __ee_ltsf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c; }
int __ee_lesf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c; }
int __ee_gtsf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c; }
int __ee_gesf2(uint32_t a, uint32_t b) { int c = cmp(a, b); CHECK("cmp", c, nat_cmp(a, b)); return c; }
int __ee_unordsf2(uint32_t a, uint32_t b) { (void)a; (void)b; return 0; }
uint32_t __ee_negsf2(uint32_t a) { return a ^ SGN; }

/* cvt.w.s: truncate, saturate */
static int32_t ee_fixsfsi(uint32_t a)
{
    int e = (int)((a >> 23) & 0xFF) - 127;
    uint32_t m = (a & 0x7FFFFF) | 0x800000, v;
    if (((a >> 23) & 0xFF) == 0 || e < 0) return 0;
    if (e >= 31) return a >> 31 ? (int32_t)0x80000000 : 0x7FFFFFFF;
    v = e >= 23 ? m << (e - 23) : m >> (23 - e);
    return a >> 31 ? -(int32_t)v : (int32_t)v;
}

/* C's (unsigned)f, as CodeWarrior builds it from cvt.w.s: below 2^31 directly, else of f - 2^31 plus 2^31 */
static uint32_t ee_fixunssfsi(uint32_t a)
{
    if (cmp(a, 0x4F000000u) < 0) return (uint32_t)ee_fixsfsi(a);
    return (uint32_t)ee_fixsfsi(ee_addsf3(a, 0x4F000000u ^ SGN)) + 0x80000000u;
}

/* 64-bit conversions (plain long is 64-bit on the EE): truncate, saturate */
int64_t __ee_fixsfdi(uint32_t a)
{
    int e = (int)((a >> 23) & 0xFF) - 127;
    uint64_t m = (a & 0x7FFFFF) | 0x800000, v;
    if (((a >> 23) & 0xFF) == 0 || e < 0) return 0;
    if (e >= 63) return a >> 31 ? INT64_MIN : INT64_MAX;
    v = e >= 23 ? m << (e - 23) : m >> (23 - e);
    return a >> 31 ? -(int64_t)v : (int64_t)v;
}
uint64_t __ee_fixunssfdi(uint32_t a)
{
    int e = (int)((a >> 23) & 0xFF) - 127;
    uint64_t m = (a & 0x7FFFFF) | 0x800000;
    if (((a >> 23) & 0xFF) == 0 || e < 0 || a >> 31) return 0;
    if (e >= 64) return UINT64_MAX;
    return e >= 23 ? m << (e - 23) : m >> (23 - e);
}

/* cvt.s.w and the wider integer conversions: truncated to 24 bits */
static uint32_t ee_floatsisf(int32_t i) { return i ? pack(i < 0 ? SGN : 0, i < 0 ? (uint64_t)-(int64_t)i : (uint64_t)i, 0) : 0; }
static uint32_t ee_floatunsisf(uint32_t i) { return i ? pack(0, i, 0) : 0; }
uint32_t __ee_floatdisf(int64_t i) { return i ? pack(i < 0 ? SGN : 0, i < 0 ? (uint64_t)0 - (uint64_t)i : (uint64_t)i, 0) : 0; }
uint32_t __ee_floatundisf(uint64_t i) { return i ? pack(0, i, 0) : 0; }

/* the exported EE operations (checked against the native result when PORT_EEFLOAT_LOG is set) */
uint32_t __nat_addsf3(uint32_t, uint32_t); uint32_t __nat_subsf3(uint32_t, uint32_t); uint32_t __nat_mulsf3(uint32_t, uint32_t);
uint32_t __nat_divsf3(uint32_t, uint32_t); uint32_t __nat_sqrtf(uint32_t); int32_t __nat_fixsfsi(uint32_t);
uint32_t __nat_fixunssfsi(uint32_t); uint32_t __nat_floatsisf(int32_t); uint32_t __nat_floatunsisf(uint32_t);
uint32_t __ee_addsf3(uint32_t a, uint32_t b) { uint32_t r = ee_addsf3(a, b); CHECK("add", r, __nat_addsf3(a, b)); return r; }
uint32_t __ee_subsf3(uint32_t a, uint32_t b) { uint32_t r = ee_addsf3(a, b ^ SGN); CHECK("sub", r, __nat_subsf3(a, b)); return r; }
uint32_t __ee_mulsf3(uint32_t a, uint32_t b) { uint32_t r = ee_mulsf3(a, b); CHECK("mul", r, __nat_mulsf3(a, b)); return r; }
uint32_t __ee_divsf3(uint32_t a, uint32_t b) { uint32_t r = ee_divsf3(a, b); CHECK("div", r, __nat_divsf3(a, b)); return r; }
uint32_t __ee_sqrtf(uint32_t a) { uint32_t r = ee_sqrtf(a); CHECK("sqrt", r, __nat_sqrtf(a)); return r; }
int32_t __ee_fixsfsi(uint32_t a) { int32_t r = ee_fixsfsi(a); CHECK("cvt.w.s", r, __nat_fixsfsi(a)); return r; }
uint32_t __ee_fixunssfsi(uint32_t a) { uint32_t r = ee_fixunssfsi(a); CHECK("f2u", r, __nat_fixunssfsi(a)); return r; }
uint32_t __ee_floatsisf(int32_t i) { uint32_t r = ee_floatsisf(i); CHECK("cvt.s.w", r, __nat_floatsisf(i)); return r; }
uint32_t __ee_floatunsisf(uint32_t i) { uint32_t r = ee_floatunsisf(i); CHECK("u2f", r, __nat_floatunsisf(i)); return r; }

/* ---- native wrappers: the port's ordinary arithmetic (SSE, the port's MXCSR) behind the soft-float calling convention, for
   the doubles of exact units and for every float operation of units built native under -msoft-float ---- */
typedef union { float f; uint32_t u; } fb_t;
typedef union { double d; uint64_t u; } db_t;
static float F(uint32_t u) { fb_t x; x.u = u; return x.f; }
static uint32_t U(float f) { fb_t x; x.f = f; return x.u; }
static double D(uint64_t u) { db_t x; x.u = u; return x.d; }
static uint64_t W(double d) { db_t x; x.d = d; return x.u; }
uint32_t __nat_addsf3(uint32_t a, uint32_t b) { return U(F(a) + F(b)); }
uint32_t __nat_subsf3(uint32_t a, uint32_t b) { return U(F(a) - F(b)); }
uint32_t __nat_mulsf3(uint32_t a, uint32_t b) { return U(F(a) * F(b)); }
uint32_t __nat_divsf3(uint32_t a, uint32_t b) { return U(F(a) / F(b)); }
uint32_t __nat_negsf2(uint32_t a) { return a ^ SGN; }
static int ncmp(float a, float b) { return a < b ? -1 : a > b ? 1 : a == b ? 0 : 2; }
static int nat_cmp(uint32_t a, uint32_t b) { return ncmp(F(a), F(b)); }
int __nat_eqsf2(uint32_t a, uint32_t b) { return F(a) != F(b); }
int __nat_nesf2(uint32_t a, uint32_t b) { return F(a) != F(b); }
int __nat_ltsf2(uint32_t a, uint32_t b) { int c = ncmp(F(a), F(b)); return c == 2 ? 1 : c; }
int __nat_lesf2(uint32_t a, uint32_t b) { int c = ncmp(F(a), F(b)); return c == 2 ? 1 : c; }
int __nat_gtsf2(uint32_t a, uint32_t b) { int c = ncmp(F(a), F(b)); return c == 2 ? -1 : c; }
int __nat_gesf2(uint32_t a, uint32_t b) { int c = ncmp(F(a), F(b)); return c == 2 ? -1 : c; }
int __nat_unordsf2(uint32_t a, uint32_t b) { return F(a) != F(a) || F(b) != F(b); }
int32_t __nat_fixsfsi(uint32_t a) { return (int32_t)F(a); }
uint32_t __nat_fixunssfsi(uint32_t a) { return (uint32_t)F(a); }
int64_t __nat_fixsfdi(uint32_t a) { return (int64_t)F(a); }
uint64_t __nat_fixunssfdi(uint32_t a) { return (uint64_t)F(a); }
uint32_t __nat_floatsisf(int32_t i) { return U((float)i); }
uint32_t __nat_floatunsisf(uint32_t i) { return U((float)i); }
uint32_t __nat_floatdisf(int64_t i) { return U((float)i); }
uint32_t __nat_floatundisf(uint64_t i) { return U((float)i); }
extern float sqrtf(float);
uint32_t __nat_sqrtf(uint32_t a) { return U(sqrtf(F(a))); }
uint64_t __nat_extendsfdf2(uint32_t a) { return W((double)F(a)); }
uint32_t __nat_truncdfsf2(uint64_t a) { return U((float)D(a)); }
uint64_t __nat_adddf3(uint64_t a, uint64_t b) { return W(D(a) + D(b)); }
uint64_t __nat_subdf3(uint64_t a, uint64_t b) { return W(D(a) - D(b)); }
uint64_t __nat_muldf3(uint64_t a, uint64_t b) { return W(D(a) * D(b)); }
uint64_t __nat_divdf3(uint64_t a, uint64_t b) { return W(D(a) / D(b)); }
uint64_t __nat_negdf2(uint64_t a) { return a ^ 0x8000000000000000ull; }
static int dcmp(double a, double b) { return a < b ? -1 : a > b ? 1 : a == b ? 0 : 2; }
int __nat_eqdf2(uint64_t a, uint64_t b) { return D(a) != D(b); }
int __nat_nedf2(uint64_t a, uint64_t b) { return D(a) != D(b); }
int __nat_ltdf2(uint64_t a, uint64_t b) { int c = dcmp(D(a), D(b)); return c == 2 ? 1 : c; }
int __nat_ledf2(uint64_t a, uint64_t b) { int c = dcmp(D(a), D(b)); return c == 2 ? 1 : c; }
int __nat_gtdf2(uint64_t a, uint64_t b) { int c = dcmp(D(a), D(b)); return c == 2 ? -1 : c; }
int __nat_gedf2(uint64_t a, uint64_t b) { int c = dcmp(D(a), D(b)); return c == 2 ? -1 : c; }
int __nat_unorddf2(uint64_t a, uint64_t b) { return D(a) != D(a) || D(b) != D(b); }
int32_t __nat_fixdfsi(uint64_t a) { return (int32_t)D(a); }
uint32_t __nat_fixunsdfsi(uint64_t a) { return (uint32_t)D(a); }
int64_t __nat_fixdfdi(uint64_t a) { return (int64_t)D(a); }
uint64_t __nat_fixunsdfdi(uint64_t a) { return (uint64_t)D(a); }
uint64_t __nat_floatsidf(int32_t i) { return W((double)i); }
uint64_t __nat_floatunsidf(uint32_t i) { return W((double)i); }
uint64_t __nat_floatdidf(int64_t i) { return W((double)i); }
uint64_t __nat_floatundidf(uint64_t i) { return W((double)i); }
