/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): pilot shape 87.4%, aligned 57.8%, 461 of 476 words; packet code like 0x312CB0.; double-to-int casts are (unsigned int) so CW calls dptoul as the original does */
#define FUN_001014c8 FUN_001014c8_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_001014c8
void FUN_001017f0(void *li, void *image);   /* sceGsExecLoadImage (port: needs a declaration) */
int FUN_00101150(int mode, int timeout);    /* sceGsSyncPath */

typedef __int128 Q;
void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);
int gfx_texSizeLog2(int a);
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
    char *tex;
    int idx;
    char padc[4];
    P31b p;
} O31b;

void FUN_0031bda0(O31b *o)
{
    P31b *p = &o->p;
    char *src = o->tex;
    int col;
    int tbl[5] = { 0, 0, 256, 128, 64 };
    int r, g, b, a;
    int w;
    int x0, y0, x1, y1;
    int u0, v0, u1, v1;
    int c1, c2;
    float d;
    float fw;
    long *q;
    int *t;

    col = *(int *)((char *)o + 36);
    a = (((unsigned)(col & 0xff000000) >> 24) + 1) >> 1;
    r = (((col & 0xff0000) >> 16) + 1) >> 1;
    g = (((col & 0xff00) >> 8) + 1) >> 1;
    b = ((col & 0xff) + 1) >> 1;
    w = tbl[o->idx];
    if (g_9bd9c8 & 2)
        b = g = r = (unsigned int)(128.0 * (1.0 - *(float *)&g_9bd9c0));
    FUN_003034b0(&c1, &c2, &d);
    if (d < 0.999f) {
        x0 = (unsigned int)(16.0 * (p->f0 - 0.1));
        x1 = (unsigned int)(16.0 * (0.1 + p->f54));
        y0 = (unsigned int)(16.0 * (p->f4 - 0.1));
        y1 = (unsigned int)(16.0 * (0.1 + p->f58));
    } else {
        y0 = (int)(16.0f * p->f4);
        x0 = (int)(16.0f * p->f0);
        x1 = (int)(16.0f * p->f54);
        y1 = (int)(16.0f * p->f58);
    }
    fw = (float)w;
    u0 = (int)(p->fc * fw);
    u1 = (int)(p->f60 * fw);
    v0 = (int)(p->f10 * fw);
    v1 = (int)(p->f64 * fw);
    if (src != (char *)g_1da4790) {
        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, w, w);
        FUN_0010cee0(0);
        FUN_001017f0(g_70000060, src);
        FUN_00101150(0, 0);
        g_1da4790 = (unsigned short *)src;
    }
    q = (long *)g_700000d0;
    g_1dc0370 = (int *)q;
    q[0] = 0x1000000000000004L;
    q[1] = 0xe;
    q[2] = 0;
    q[3] = 0x3f;
    q = (long *)(g_1dc0370 + 8);
    g_1dc0370 = (int *)q;
    *q = (((long)gfx_texSizeLog2(w) << 26) | 0x13480 | ((long)gfx_texSizeLog2(w) << 30) | 0x400000000L) | 0x2000000000000000L;
    q[1] = 6;
    q[2] = 0;
    q[3] = 0x14;
    q[4] = 5;
    q[5] = 8;
    q[6] = 0x60ab400000008001L;
    q[7] = 0x513513;
    t = g_1dc0370;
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
    g_1dc0370[1] = g_9cb280 ? (((y0 + 0x7fff + 1) - 0x8000) * 448 / 480 + 0x7fff + 1) & ~15 : y0 + 0x7fff + 1;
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
    g_1dc0370[1] = g_9cb280 ? ((y1 + 0x7fff + 1) - 0x8000) * 448 / 480 + 0x7fff + 1 : y1 + 0x7fff + 1;
    g_1dc0370[2] = -0x57cd;
    g_1dc0370[3] = 0;
    *(Q *)0x70000190 = 0;
    *(int *)0x70000190 = 0x70000000;
    *(Q *)0x700000c0 = 0;
    *(int *)0x700000c0 = 0x1000000c;
    g_1dc0370 += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100)
        ;
}
