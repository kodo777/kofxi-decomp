/* libvu0 functions of the stage node transforms (VU0 macro mode in the original), in portable C: the port compiles this file as
   host code, and scripts/mipsdiff checks each function against the original library code by compiling it with CodeWarrior
   (`mipsdiff.py check host --src port/sdk/pure/libvu0.c --record`; docs/PORT.md 'VU0 macro mode in ee.py').
   Every VU0 operation is one helper call, in the original's order, so each product and each sum is rounded where the VU rounds it
   (ACC + fs*ft: the product first, then the sum; docs/PORT.md, rule madd_fused). The FPU and the VU0 round the same way (the
   SCPH-50000 run of 2026-12-28: adder with one guard bit, multiplier and divider without an exact model; docs/FLOAT-AUDIT.md
   section 5), so mipsdiff's CodeWarrior build of this file runs the same arithmetic as the original; the host build (the port's
   MXCSR: toward zero, denormals as zero) is not exact there. The sign of a zero sum (-0 only for -0 + -0) is decided explicitly
   when both operands are zero. Products stay separate statements or helper calls: CodeWarrior fuses `x = x + a * b` into madd.s,
   whose overflow rule differs from mul.s then add.s. Pointers are aligned down to 16 bytes as lq/lqc2 do.
   The originals bracket the work with the library's interrupt guard (0x116EA0/0x116EF0: DI, then EI if it was enabled); a host
   build has no interrupts, so there is none here. No host headers, no plain `long`. */

typedef union { float f; unsigned int u; } vu_bits;

static float fb(unsigned int u) { vu_bits b; b.u = u; return b.f; }
static unsigned int bf(float f) { vu_bits b; b.f = f; return b.u; }

/* VADD lane: an exact zero sum is +0, -0 only when both operands are -0 (zero and denormal operands count as zero) */
static float vadd(float a, float b)
{
    if (a == 0.0f && b == 0.0f) return fb(bf(a) & bf(b) & 0x80000000u);
    return a + b;
}

/* VSUB lane: a - b; both zero: -0 only for -0 - +0 */
static float vsub(float a, float b)
{
    if (a == 0.0f && b == 0.0f) return fb(bf(a) & ~bf(b) & 0x80000000u);
    return a - b;
}

static float vmul(float a, float b) { return a * b; }

extern float sqrtf(float);

/* VSQRT: the root of |x|; zero (and denormal) gives +0 */
static float vsqrt(float x)
{
    if (x == 0.0f) return 0.0f;
    return sqrtf(x < 0.0f ? -x : x);
}

#define ALIGN16(p) ((unsigned int *)((unsigned int)(p) & ~15u))

/* out = in * R, one row at a time (VMULAx, VMADDAy, VMADDAz, VMADDw): out[l] = R0[l]*x + R1[l]*y + R2[l]*z + R3[l]*w, the
   sum built left to right with every product rounded first. A row is read before it is written (in-place calls work). */
static void vu_apply(unsigned int *out, const float R[4][4], const unsigned int *in)
{
    int i, l;
    for (i = 0; i < 4; i++) {
        float x = fb(in[4 * i]), y = fb(in[4 * i + 1]), z = fb(in[4 * i + 2]), w = fb(in[4 * i + 3]);
        float r[4];
        for (l = 0; l < 4; l++) {
            float acc = vmul(R[0][l], x);
            acc = vadd(acc, vmul(R[1][l], y));
            acc = vadd(acc, vmul(R[2][l], z));
            r[l] = vadd(acc, vmul(R[3][l], w));
        }
        for (l = 0; l < 4; l++) out[4 * i + l] = bf(r[l]);
    }
}

/* sceVu0MulMatrix(m0, m1, m2) (0x103418): m0 = m2 x m1 in the VU's row-vector order: row i of the result is
   m1[0]*m2[i].x + m1[1]*m2[i].y + m1[2]*m2[i].z + m1[3]*m2[i].w. m1 is read whole first. */
void FUN_00103418(float *m0, float *m1, float *m2)
{
    unsigned int *a = ALIGN16(m1);
    float R[4][4];
    int i;
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = fb(a[i]);
    vu_apply(ALIGN16(m0), R, ALIGN16(m2));
}

/* sceVu0AddVector(v0, v1, v2) (0x1038A8): v0 = v1 + v2, four lanes */
void FUN_001038a8(float *v0, float *v1, float *v2)
{
    unsigned int *d = ALIGN16(v0), *a = ALIGN16(v1), *b = ALIGN16(v2);
    float r[4];
    int l;
    for (l = 0; l < 4; l++) r[l] = vadd(fb(a[l]), fb(b[l]));
    for (l = 0; l < 4; l++) d[l] = bf(r[l]);
}

/* sceVu0TransMatrix(m0, m1, tv) (0x103A48): m0 = m1 with tv.xyz added to row 3's xyz (row 3's w and rows 0-2 copied as bits) */
void FUN_00103a48(float *m0, float *m1, float *tv)
{
    unsigned int *d = ALIGN16(m0), *s = ALIGN16(m1), *t = ALIGN16(tv);
    unsigned int c[16];
    int i;
    for (i = 0; i < 16; i++) c[i] = s[i];
    for (i = 0; i < 3; i++) c[12 + i] = bf(vadd(fb(c[12 + i]), fb(t[i])));
    for (i = 0; i < 16; i++) d[i] = c[i];
}

/* sceVu0CopyVector(v0, v1) (0x103AC8): 16 bytes */
void FUN_00103ac8(float *v0, float *v1)
{
    unsigned int *d = ALIGN16(v0), *s = ALIGN16(v1);
    unsigned int c0 = s[0], c1 = s[1], c2 = s[2], c3 = s[3];
    d[0] = c0; d[1] = c1; d[2] = c2; d[3] = c3;
}

/* sceVu0CopyMatrix(m0, m1) (0x103B18): 64 bytes, read whole before writing */
void FUN_00103b18(float *m0, float *m1)
{
    unsigned int *d = ALIGN16(m0), *s = ALIGN16(m1);
    /* scalars, not a stack buffer: the snapshot seeds pass callers' stack matrices, which can lie where a buffer would */
    unsigned int c0 = s[0], c1 = s[1], c2 = s[2], c3 = s[3], c4 = s[4], c5 = s[5], c6 = s[6], c7 = s[7];
    unsigned int c8 = s[8], c9 = s[9], c10 = s[10], c11 = s[11], c12 = s[12], c13 = s[13], c14 = s[14], c15 = s[15];
    d[0] = c0; d[1] = c1; d[2] = c2; d[3] = c3; d[4] = c4; d[5] = c5; d[6] = c6; d[7] = c7;
    d[8] = c8; d[9] = c9; d[10] = c10; d[11] = c11; d[12] = c12; d[13] = c13; d[14] = c14; d[15] = c15;
}

/* sceVu0UnitMatrix(m0) (0x103CC0): the identity (+0 elsewhere); rows written 3, 2, 1, 0 */
void FUN_00103cc0(float *m0)
{
    unsigned int *d = ALIGN16(m0);
    int i;
    for (i = 15; i >= 0; i--) d[i] = (i % 5 == 0) ? 0x3F800000u : 0;
}

/* 0x103D18 (library-internal): sin and cos of the angle from the caller's a = pi/2 -+ angle. s = a + c3*a^3 + c2*a^5 + c1*a^7
   + c0*a^9 (the coefficients at 0x3584A0, each term built as c*a*(a*a)^k in the VU's order), then cos-like c = sqrt(1 - s*s)
   (VSQRT), negated when the angle was negative. *ps gets the signed root (vf4.x), *pc the polynomial (vf4.y). */
static void vu_sincos(float a, int neg, float *ps, float *pc)
{
    float c0 = fb(0x362E9C14u), c1 = fb(0xB94FB21Fu), c2 = fb(0x3C08873Eu), c3 = fb(0xBE2AAAA4u);
    float a2 = vmul(a, a);
    float t0 = vmul(vmul(vmul(vmul(vmul(c0, a), a2), a2), a2), a2);
    float t1 = vmul(vmul(vmul(vmul(c1, a), a2), a2), a2);
    float t2 = vmul(vmul(vmul(c2, a), a2), a2);
    float t3 = vmul(vmul(c3, a), a2);
    float x = vadd(0.0f, a);
    float s, q;
    x = vadd(x, t3);
    x = vadd(x, t2);
    x = vadd(x, t1);
    x = vadd(x, t0);
    s = vadd(0.0f, x);
    q = vadd(0.0f, vsqrt(vsub(1.0f, vmul(s, s))));
    *ps = neg ? vsub(0.0f, q) : vadd(0.0f, q);
    *pc = s;
}

/* the angle step the three rotations share (FPU, as in the original): a = pi/2 + angle for a negative angle, else pi/2 - angle */
static void vu_rot_sincos(float angle, float *ps, float *pc)
{
    float h = fb(0x3FC90FDBu);
    if (angle < 0.0f) vu_sincos(h + angle, 1, ps, pc);
    else vu_sincos(h - angle, 0, ps, pc);
}

/* sceVu0RotMatrixZ(m0, m1, rz) (0x103D90): m0 = m1 x Rz, Rz rows (c, s, 0, 0), (-s, c, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1) */
void FUN_00103d90(float rz, float *m0, float *m1)
{
    float s, c, R[4][4];
    int i;
    vu_rot_sincos(rz, &s, &c);
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = fb(i == 10 || i == 15 ? 0x3F800000u : 0);
    R[0][1] = vadd(0.0f, s); R[0][0] = vadd(0.0f, c);
    R[1][0] = vsub(0.0f, s); R[1][1] = vadd(0.0f, c);
    vu_apply(ALIGN16(m0), (const float (*)[4])R, ALIGN16(m1));
}

/* sceVu0RotMatrixX(m0, m1, rx) (0x103E80): rows (1, 0, 0, 0), (0, c, s, 0), (0, -s, c, 0), (0, 0, 0, 1) */
void FUN_00103e80(float rx, float *m0, float *m1)
{
    float s, c, R[4][4];
    int i;
    vu_rot_sincos(rx, &s, &c);
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = 0.0f;
    R[0][0] = vadd(0.0f, 1.0f); R[3][3] = vadd(0.0f, 1.0f);
    R[1][2] = vadd(0.0f, s); R[1][1] = vadd(0.0f, c);
    R[2][1] = vsub(0.0f, s); R[2][2] = vadd(0.0f, c);
    vu_apply(ALIGN16(m0), (const float (*)[4])R, ALIGN16(m1));
}

/* sceVu0RotMatrixY(m0, m1, ry) (0x103F78): rows (c, 0, -s, 0), (0, 1, 0, 0), (s, 0, c, 0), (0, 0, 0, 1) */
void FUN_00103f78(float ry, float *m0, float *m1)
{
    float s, c, R[4][4];
    int i;
    vu_rot_sincos(ry, &s, &c);
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = 0.0f;
    R[1][1] = vadd(0.0f, 1.0f); R[3][3] = vadd(0.0f, 1.0f);
    R[0][2] = vsub(0.0f, s); R[0][0] = vadd(0.0f, c);
    R[2][0] = vadd(0.0f, s); R[2][2] = vadd(0.0f, c);
    vu_apply(ALIGN16(m0), (const float (*)[4])R, ALIGN16(m1));
}

/* ---- 2026-12-25: the stage camera (stage_buildViewMatrices) and the vector helpers it reaches ---- */

/* a 64-byte local matrix aligned to 16 like the original's stack frame (ALIGN16 would move an unaligned host array) */
#define LOCAL_MATRIX(name) unsigned int name##_buf[20]; float *name = (float *)(((unsigned int)name##_buf + 15u) & ~15u)

/* sceVu0OuterProduct(v0, v1, v2) (0x1034A8): VOPMULA then VOPMSUB, xyz = v1 x v2 with each product rounded before the
   difference: x = v1.y*v2.z - v2.y*v1.z, y = v1.z*v2.x - v2.z*v1.x, z = v1.x*v2.y - v2.x*v1.y; w = w - w of a register the
   function never loads, which is +0 for every value (VSUB of equal operands). */
void FUN_001034a8(float *v0, float *v1, float *v2)
{
    unsigned int *d = ALIGN16(v0), *a = ALIGN16(v1), *b = ALIGN16(v2);
    float ax = fb(a[0]), ay = fb(a[1]), az = fb(a[2]), bx = fb(b[0]), by = fb(b[1]), bz = fb(b[2]);
    float x = vsub(vmul(ay, bz), vmul(by, az));
    float y = vsub(vmul(az, bx), vmul(bz, ax));
    float z = vsub(vmul(ax, by), vmul(bx, ay));
    d[0] = bf(x); d[1] = bf(y); d[2] = bf(z); d[3] = 0;
}

/* sceVu0Normalize(v0, v1) (0x103588): s = (x*x + y*y) + z*z (products rounded first), Q = sqrt(s) (VSQRT), then Q = 1 / Q
   (VDIV of vf0.w by Q moved through a lane), xyz = v1.xyz * Q; w = +0 (the result register is cleared with VSUB vf0 - vf0). */
void FUN_00103588(float *v0, float *v1)
{
    unsigned int *d = ALIGN16(v0), *a = ALIGN16(v1);
    float x = fb(a[0]), y = fb(a[1]), z = fb(a[2]);
    float s = vadd(vadd(vmul(x, x), vmul(y, y)), vmul(z, z));
    float q = vadd(0.0f, vsqrt(s));
    float r = 1.0f / q;
    d[0] = bf(vmul(x, r)); d[1] = bf(vmul(y, r)); d[2] = bf(vmul(z, r)); d[3] = 0;
}

/* sceVu0InversMatrix(m0, m1) (0x103690): the inverse of a rigid transform: rows 0-2 of m0 are the transposed 3x3 of m1 with
   w = +0, row 3 is -(t . row j) for t = m1[3].xyz with m1[3].w kept: x = 0 - ((r0.x*t.x + r0.y*t.y) + r0.z*t.z), y the same with row 1, and so on
   (VMULAx, VMADDAy, VMADDz, then VSUB from a zero lane). m1 is read whole first. */
void FUN_00103690(float *m0, float *m1)
{
    unsigned int *d = ALIGN16(m0), *s = ALIGN16(m1);
    unsigned int c[16];
    float t[3], r[3];
    int i, l;
    for (i = 0; i < 16; i++) c[i] = s[i];
    for (l = 0; l < 3; l++) t[l] = fb(c[12 + l]);
    for (l = 0; l < 3; l++) {
        float acc = vmul(fb(c[4 * l]), t[0]);
        acc = vadd(acc, vmul(fb(c[4 * l + 1]), t[1]));
        r[l] = vadd(acc, vmul(fb(c[4 * l + 2]), t[2]));
    }
    for (i = 0; i < 3; i++) {
        for (l = 0; l < 3; l++) d[4 * i + l] = c[4 * l + i];
        d[4 * i + 3] = 0;
    }
    for (l = 0; l < 3; l++) d[12 + l] = bf(vsub(0.0f, r[l]));
    d[15] = c[15];
}

/* sceVu0ScaleVector(v0, v1, s) (0x1039E0): v0 = v1 * s, four lanes (VMULx). The game declares the float first. */
void FUN_001039e0(float s, float *v0, float *v1)
{
    unsigned int *d = ALIGN16(v0), *a = ALIGN16(v1);
    float r[4];
    int l;
    for (l = 0; l < 4; l++) r[l] = vmul(fb(a[l]), s);
    for (l = 0; l < 4; l++) d[l] = bf(r[l]);
}

/* sceVu0DivVector(v0, v1, q) (0x103740): Q = 1 / q (VDIV of vf0.w by q), v0 = v1 * Q, four lanes */
void FUN_00103740(float *v0, float *v1, float q)
{
    unsigned int *d = ALIGN16(v0), *a = ALIGN16(v1);
    float Q = 1.0f / q, r[4];
    int l;
    for (l = 0; l < 4; l++) r[l] = vmul(fb(a[l]), Q);
    for (l = 0; l < 4; l++) d[l] = bf(r[l]);
}

/* sceVu0CameraMatrix(m, p, zd, yd) (0x104148): the libvu0 camera: m0 = unit, xd = yd x zd, m0[0] = normalize(xd),
   m0[2] = normalize(zd), m0[1] = m0[2] x m0[0], m0 = m0 translated by p, m = inverse(m0). Through the functions above, in the
   original's call order. */
void FUN_00104148(float *m, float *p, float *zd, float *yd)
{
    LOCAL_MATRIX(m0);
    unsigned int xd_buf[8]; float *xd = (float *)(((unsigned int)xd_buf + 15u) & ~15u);
    FUN_00103cc0(m0);
    FUN_001034a8(xd, yd, zd);
    FUN_00103588(m0, xd);
    FUN_00103588(m0 + 8, zd);
    FUN_001034a8(m0 + 4, m0 + 8, m0);
    FUN_00103a48(m0, m0, p);
    FUN_00103690(m, m0);
}

/* sceVu0ViewScreenMatrix(m, scrz, ax, ay, cx, cy, zmin, zmax, nearz, farz) (0x104320; farz is the ninth float, on the stack in
   the EE ABI): FPU arithmetic in the original's order, d = -nearz + farz, a = farz * nearz * (-zmin + zmax) / d,
   c = (-zmax * nearz + zmin * farz) / d (two roundings, never a fused madd.s: see below); m = unit with m[0][0] = m[1][1] = scrz, m[2][2] = m[3][3] = 0, m[2][3] = m[3][2] = 1;
   mt = unit with mt[0][0] = ax, mt[1][1] = ay, mt[2][2] = a, mt[3][0] = cx, mt[3][1] = cy, mt[3][2] = c; m = MulMatrix(m, mt, m). */
void FUN_00104320(float *m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    LOCAL_MATRIX(mt);
    unsigned int *d = ALIGN16(m);
    float dz = -zmin + zmax;
    float a = farz * nearz;
    float c = vmul(-zmax, nearz);   /* through the helpers: CodeWarrior fuses `c = -zmax * nearz; c = c + zmin * farz` */
    float e = vmul(zmin, farz);     /* into mula.s/madd.s, and an overflowing madd product gives the product (rule madd_fused) */
    float den;
    a = a * dz;
    c = vadd(c, e);
    den = -nearz + farz;
    a = a / den;
    c = c / den;
    FUN_00103cc0(m);
    d[5] = bf(scrz); d[0] = bf(scrz); d[10] = 0; d[15] = 0; d[11] = 0x3F800000u; d[14] = 0x3F800000u;
    FUN_00103cc0(mt);
    mt[0] = ax; mt[5] = ay; mt[10] = a; mt[12] = cx; mt[13] = cy; mt[14] = c;
    FUN_00103418(m, mt, m);
}

/* FUN_00309d70(out, m, in, n) (0x309D70): game code, but VU0 macro-mode asm only (no C in the matched build: QUEUE.md `skip`),
   so it lives here with the library functions it resembles. For each of n vectors (a do-while: n is at least 1 in every call):
   v = in * m (VMULAx, VMADDAy, VMADDAz, VMADDw over m's rows), then Q = 1 / v.w and v.xyz *= Q (perspective divide, w kept).
   m is loaded once before the loop; each pointer is aligned down per access as lqc2/sqc2 do. */
void FUN_00309d70(float *out, void *m, int in, int n)
{
    unsigned int *M = ALIGN16(m);
    float R[4][4];
    int i;
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = fb(M[i]);
    do {
        unsigned int *v = ALIGN16(in), *o = ALIGN16(out);
        float x = fb(v[0]), y = fb(v[1]), z = fb(v[2]), w = fb(v[3]), r[4], Q;
        int l;
        for (l = 0; l < 4; l++) {
            float acc = vmul(R[0][l], x);
            acc = vadd(acc, vmul(R[1][l], y));
            acc = vadd(acc, vmul(R[2][l], z));
            r[l] = vadd(acc, vmul(R[3][l], w));
        }
        Q = 1.0f / r[3];
        for (l = 0; l < 3; l++) o[l] = bf(vmul(r[l], Q));
        o[3] = bf(r[3]);
        n--; in += 16; out += 4;
    } while (n != 0);
}

/* VFTOI4 lane: x * 16 to int, toward zero, saturated (an exponent field of 255 is a large number on the VU, not inf/NaN) */
static int vftoi4(float x)
{
    unsigned int u = bf(x), e = (u >> 23) & 0xFF;
    if (e == 0) return 0;
    if (e + 4 >= 158) return (u >> 31) ? (int)0x80000000u : 0x7FFFFFFF;
    return (int)(x * 16.0f);
}

/* FUN_00309ca0(out, m, in, n) (0x309CA0): game code in VU0 macro mode like 0x309D70 (QUEUE.md `skip`), the screen-space
   version: each of n vectors is transformed and divided by w as there, then clipped: VSUB x - 0, y - 0, w - 0 and 4096 - x,
   4096 - y, and if any of them is zero or negative (the sticky sign/zero status bits, 0xC0) the out qword is the constant at
   0x3C0710 (0, 0, 0, 0x08000000: an ADC-flagged XYZ word); otherwise VFTOI4 of (x, y, z, 0) (w replaced by vi0). */
void FUN_00309ca0(void *out, void *m, int in, int n)
{
    unsigned int *M = ALIGN16(m), *K = ALIGN16(0x3C0710);
    unsigned int k0 = K[0], k1 = K[1], k2 = K[2], k3 = K[3];
    unsigned int o_ = (unsigned int)out, i_ = (unsigned int)in;
    float R[4][4];
    int i;
    for (i = 0; i < 16; i++) R[i >> 2][i & 3] = fb(M[i]);
    do {
        unsigned int *v = ALIGN16(i_), *o = ALIGN16(o_);
        float x = fb(v[0]), y = fb(v[1]), z = fb(v[2]), w = fb(v[3]), r[4], Q, t[5];
        int l, clip = 0;
        for (l = 0; l < 4; l++) {
            float acc = vmul(R[0][l], x);
            acc = vadd(acc, vmul(R[1][l], y));
            acc = vadd(acc, vmul(R[2][l], z));
            r[l] = vadd(acc, vmul(R[3][l], w));
        }
        Q = 1.0f / r[3];
        for (l = 0; l < 3; l++) r[l] = vmul(r[l], Q);
        t[0] = vsub(r[0], 0.0f); t[1] = vsub(r[1], 0.0f); t[2] = vsub(r[3], 0.0f);
        t[3] = vsub(4096.0f, r[0]); t[4] = vsub(4096.0f, r[1]);
        for (l = 0; l < 5; l++) if (t[l] == 0.0f || (bf(t[l]) >> 31)) clip = 1;
        if (clip) { o[0] = k0; o[1] = k1; o[2] = k2; o[3] = k3; }
        else { o[0] = (unsigned int)vftoi4(r[0]); o[1] = (unsigned int)vftoi4(r[1]); o[2] = (unsigned int)vftoi4(r[2]); o[3] = 0; }
        n--; i_ += 16; o_ += 16;
    } while (n != 0);
}
