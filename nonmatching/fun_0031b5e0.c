/* NON-MATCHING best attempt: best 99.7%: 494 words against 493, block 1 now identical (98.9 -> 99.7: second parameter n and explicit fptodp(arg, n, x) with k = one_; k = k - call, as in sibling 0x31bda0). Left: one extra move in the fade block (move s0,v0 after dpsub, then lui v0/move a1,s0 where the target has lui v1/move a1,v0), because k holds both the 1.0 and the difference. Tried with explain, none better: tex/tex2 loaded after the colours with the implicit conversion (22 words differ); k = 128.0 * k as a third statement (495 words, two extra moves); 128.0 * (one_ - fptodp(arg, n, x)) directly, with an inline one() on the left, with a const float 1.0f on the left, with single-assignment k plus k = k in do-while(0), with a union member holding 1.0 (all 492 words: 1.0 propagated and built after the call); k - (k = call()) (491, k read after the call). Not tested: long k = 0x3ff0000000000000L with long prototypes, k = dptoui(dpmul(.., dpsub(k, fptodp(arg, n, x)))) then r = g = b = k (target s0 holds the 1.0 and then r). Next: that, then permuter */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in FUN_00316370 */
void FUN_001017f0(void *li, void *image);
int FUN_00101150(int mode, int timeout);
extern void FUN_003034b0(int *, int *, float *);
extern int g_4037b0[];

typedef struct {
    float f0, f4;
    char pad8[4];
    float fc, f10;
    char pad14[0x54 - 0x14];
    float f54, f58;
    char pad5c[4];
    float f60, f64;
} P31b;

typedef struct {
    int tex;
    int tex2;
    char pad8[4];
    int idx;
    P31b p;
} O31b;

static const double one_ = 1.0;   /* a literal 1.0 is built after the fptodp call, a const object before it (s0) */

/* arg and n stay live (a0, a1) into the first call: this keeps both registers out of block 1, as in the target */
extern double fptodp(void *, int, float);
void FUN_0031b5e0(void *arg, int n)
{
    int x0, x1, y0, y1;
    O31b *o = (O31b *)arg;
    int tex2, tex;
    P31b *p;
    int u0, u1, v0, v1;
    unsigned int r, g, b, a;
    int col;
    int c1, c2;
    float d;
    int idx;
    int *t;
    long *q;

    tex = o->tex;
    tex2 = o->tex2;
    col = *(int *)((char *)o + 36);
    a = (unsigned)(col & 0xff000000) >> 24;
    r = (col & 0xff0000) >> 16;
    g = (col & 0xff00) >> 8;
    b = col & 0xff;
    a = (int)(a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    p = &o->p;
    if (g_9bd9c8 & 2) {
        double k = one_;

        k = k - fptodp(arg, n, *(float *)&g_9bd9c0);
        r = g = b = (unsigned int)(128.0 * k);
    }
    FUN_003034b0(&c1, &c2, &d);
    if (d < 0.999f) {
        x0 = (unsigned int)(16.0 * (p->f0 - 0.1));
        x1 = (unsigned int)(16.0 * (0.1 + p->f54));
        y0 = (unsigned int)(16.0 * (p->f4 - 0.1));
        y1 = (unsigned int)(16.0 * (0.1 + p->f58));
    } else {
        x0 = (int)(16.0f * p->f0);
        x1 = (int)(16.0f * p->f54);
        y0 = (int)(16.0f * p->f4);
        y1 = (int)(16.0f * p->f58);
    }
    u0 = (unsigned int)(512.0 * p->fc);
    u1 = (unsigned int)(512.0 * p->f60);
    v0 = (unsigned int)(512.0 * p->f10);
    v1 = (unsigned int)(512.0 * p->f64);
    idx = o->idx;
    if (tex != g_1da4780) {
        FUN_001014c8(g_70000000, 0x3e80, 1, 2, 0, 0, 16, 16);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000000, (void *)tex);
        FUN_00101150(0, 0);
        g_1da4780 = tex;
    }
    if (tex2 != ((int *)&g_1da4790)[idx]) {
        FUN_001014c8(g_70000060, (short)g_4037b0[idx], 8, 0x13, 0, 0, 512, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, (void *)tex2);
        FUN_00101150(0, 0);
        ((int *)&g_1da4790)[idx] = tex2;
    }
    g_1dc0370 = (int *)g_700000d0;
    q = (long *)g_1dc0370;
    q[0] = 0x1000000000000004L;
    q[1] = 0xe;
    q[2] = 0;
    q[3] = 0x3f;
    q[4] = 0x2017d00665320000L | g_4037b0[idx];
    q[5] = 6;
    q[6] = 0;
    q[7] = 0x14;
    q[8] = 5;
    q[9] = 8;
    q[10] = 0x60ab400000008001L;
    q[11] = 0x513513;
    t = *(int *volatile *)&g_1dc0370;
    g_1dc0370 = t + 24;
    t[24] = u0 * 16;
    g_1dc0370[1] = v0 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x0 + 0x7fff + 1;
    g_1dc0370[1] = g_9cb280 ? ((int)(y0 + 0x7fff + 1 - 0x8000u) * 448 / 480 + 0x7fff + 1) & ~15 : y0 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = u1 * 16;
    g_1dc0370[1] = v1 * 16;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = r;
    g_1dc0370[1] = g;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    t = g_1dc0370;
    g_1dc0370 = t + 4;
    t[4] = x1 + 0x7fff + 1;
    g_1dc0370[1] = g_9cb280 ? (int)(y1 + 0x7fff + 1 - 0x8000u) * 448 / 480 + 0x7fff + 1 : y1 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
