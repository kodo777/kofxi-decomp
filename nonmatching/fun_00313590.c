/* NON-MATCHING best attempt: best 2.4%: only a skeleton written (1 attempt). 3 KB GS tile/quad drawer, 544-byte frame with every local spilled via sq/sw. Decoded: a0->ptr(hdr: +12 off,+16 w,+18 h,+24 bpp, +22 flg!=0 -> unaligned-store crash stub), rows/cols u8 at +20/+21 of a0[0], rot loop x4 using FUN_003128d0/FUN_00312900 (cos/sin) + float->double->int (+0.5) via 1224c0/122918/122f78, 4 GIF vertex pushes through g_1dc0370 (PUSH = t=g; g=t+4; t[4]=a; g[1..3]=b,c,d) with 9cb280 scale branch (*0x1c0/480), then 700000c0 DMA + 102810 wait. Needs full write-up of the unrolled quad blocks; not started. */
#include "symbols.h"

extern float FUN_00312900(int a);
extern float FUN_003128d0(int a);
extern int FUN_00312c20(int a);
extern void FUN_00101150(int, int);
extern void FUN_001017f0(int, int);
extern int g_1dc4790;

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct {
    unsigned char b0, b1, b2, b3;
    int w4;
    int w8;
    int pix;
    unsigned char rows, cols;
    unsigned short flags;
    int w14;
    int w18, w1c, w20, w24;
    int ang;
    int ox, oy;
} Arg313590;

typedef struct {
    int pad0[3];
    int off;
    short w, h;
    unsigned char mode, x15;
    unsigned short flg;
    unsigned char bpp;
} Hdr313590;

#define PUSH(a, b, c, d) \
    { int *t = g_1dc0370; g_1dc0370 = t + 4; t[4] = (a); g_1dc0370[1] = (b); g_1dc0370[2] = (c); g_1dc0370[3] = (d); }

#define VTX(sx, sy, tx, ty, sw2, sh2) \
    PUSH(ty, tx, 0, 0)

/* FUN_00313590 0x313590, 3056 bytes */
void FUN_00313590(Arg313590 **ap)
{
    Arg313590 *a = *ap;
    unsigned rows = a->rows;
    unsigned cols = a->cols;
    Hdr313590 *h = (Hdr313590 *)a;
    int w = h->w;
    int hh = h->h;
    int pix = a->pix;
    char *q = (char *)h + h->off;
    int step;
    int xs, ys;
    int x0, y0;
    int u0, u1, v0, v1, k;
    int px[4], py[4];
    float c, s;
    unsigned r, cc;

    step = w * hh * 2;
    if (h->bpp == 2)
        step = w * hh * 4;
    if (h->flg)
        ((Unal *)0)->v = 1;
    xs = w * a->w20 >> 8;
    x0 = a->w14;
    ys = hh * a->w24 >> 8;
    y0 = a->w18;
    (void)step; (void)xs; (void)ys; (void)x0; (void)y0; (void)u0; (void)u1; (void)v0; (void)v1;
    (void)k; (void)px; (void)py; (void)c; (void)s; (void)r; (void)cc; (void)q; (void)pix;
    c = FUN_003128d0(a->ang);
    s = FUN_00312900(a->ang);
}
