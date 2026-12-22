/* NON-MATCHING best attempt: best 96.0%: length (476 words), frame, spills, fade block and the whole packet part have the right code; only scheduling and registers of the first block (words 3-53) differ. Fixed: FUN_00316370 recipe (non-volatile g_1dc0370, header, tail order, void *arg); first bump t = *(int *volatile *)&g_1dc0370; r,g,b,a unsigned declared in that order; the early 1.0 (dsll32 s0 before fptodp, move a0,s0 after) comes from a file-scope static const double one_ = 1.0 instead of a literal: this should also fix sibling 0x31b5e0 item (1). p = &o->p as a statement after the tbl initialiser (not a declaration initialiser) fixes the lui order and v0 reuse. Left: target keeps a0 and a1 busy through block 1 (temps a2/v1, idx and col in a3, tbl address in t0); ours still uses a1/a0. Same 476 words: tex;w;p;in-place halving 95.6%, there a comes before r as in the target but tex loads before idx. No effect on the 1.0: volatile read, k local, inline helper, 1.0L, explicit dpsub/cvt calls; opt_propagation off breaks the function (450 words). No effect on block 1: o assigned late, const tbl, typed param, two reused temps. For a match the unit also needs its table template: fn.py start with --rodata 0x3D0930 0x3D0944 (not tried). Next: permuter */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in FUN_00316370 */
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage (port: needs a declaration) */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */
extern void FUN_003034b0(int *, int *, float *);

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
    char pad0[4];
    unsigned short *tex;
    int idx;
    char padc[4];
    P31b p;
} O31b;

static const double one_ = 1.0;   /* a literal 1.0 is built after the fptodp call, a const object before it (s0) */

/* FUN_0031bda0 0x31BDA0, 1904 bytes */
void FUN_0031bda0(void *arg)
{
    int w;
    int x0, x1, y0, y1;
    O31b *o = (O31b *)arg;
    unsigned short *tex;
    P31b *p;
    int u0, u1, v0, v1;
    unsigned int r, g, b, a;
    int tbl[5] = { 0, 0, 256, 128, 64 };
    int c1, c2;
    float d;
    float fw;
    long *h;
    long *q;
    int *t;

#define COL (*(int *)((char *)o + 36))
    tex = o->tex;
    a = (int)(((unsigned)(COL & 0xff000000) >> 24) + 1) >> 1;
    r = (((COL & 0xff0000) >> 16) + 1) >> 1;
    g = (((COL & 0xff00) >> 8) + 1) >> 1;
    b = ((COL & 0xff) + 1) >> 1;
    w = tbl[o->idx];
    p = &o->p;
    if (g_9bd9c8 & 2)
        r = g = b = (unsigned int)(128.0 * (one_ - *(float *)&g_9bd9c0));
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
    fw = (float)w;
    u0 = (int)(p->fc * fw);
    u1 = (int)(p->f60 * fw);
    v0 = (int)(p->f10 * fw);
    v1 = (int)(p->f64 * fw);
    if (tex != g_1da4790) {
        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, (short)w, (short)w);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, tex);
        FUN_00101150(0, 0);
        g_1da4790 = tex;
    }
    g_1dc0370 = (int *)g_700000d0;
    h = (long *)g_1dc0370;
    h[0] = 0x1000000000000004L;
    h[1] = 0xe;
    h[2] = 0;
    h[3] = 0x3f;
    q = (long *)(*(int *volatile *)&g_1dc0370 + 8);
    g_1dc0370 = (int *)q;
    *q = (((long)gfx_texSizeLog2(w) << 26) | 0x13480 | ((long)gfx_texSizeLog2(w) << 30) | 0x400000000L) | 0x2000000000000000L;
    q[1] = 6;
    q[2] = 0;
    q[3] = 0x14;
    q[4] = 5;
    q[5] = 8;
    q[6] = 0x60ab400000008001L;
    q[7] = 0x513513;
    t = *(int *volatile *)&g_1dc0370;
    g_1dc0370 = t + 16;
    t[16] = u0 * 16;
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
