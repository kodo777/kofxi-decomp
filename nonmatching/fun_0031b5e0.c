/* NON-MATCHING best attempt: best 98.9%: same length as the target (493 words); only scheduling and registers of the first block (words 3-37) differ. Fixed: the early 1.0 (dsll32 s0 before fptodp, move a0,s0 after) = file-scope static const double one_ = 1.0 instead of a literal (98.0 -> 98.6, as in sibling 0x31bda0); p = &o->p as a statement after the colour halving, not a declaration initialiser (98.6 -> 98.9, brings lui 0xff up to the target slot). Left: target keeps a0 and a1 out of block 1: temps are a2/a3/t0 where ours uses a0/a1/a2/a3 (0xff000000 in a3, 0xff in a2, col in t0), and col is loaded before tex/tex2 (ours tex, tex2, col). Same residue as sibling 0x31bda0. Not tried on this version: tex/tex2 assigned after col or after the colours, o->col as a struct member repeated instead of the col local, col read through p (p+0x14). Next: these three, then permuter */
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

void FUN_0031b5e0(void *arg)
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
    if (g_9bd9c8 & 2)
        r = g = b = (unsigned int)(128.0 * (one_ -*(float *)&g_9bd9c0));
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
