#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in gfx_drawSpriteEntryRotatedCallback */

typedef struct {
    char pad0[0x18];
    unsigned char fmt;
    char pad19[3];
    unsigned short w;
    unsigned short h;
    unsigned short data[1];
} Tex;

typedef struct {
    Tex *t;
    int pad4;
    int pk8;
    int pkC;
    int x;
    int y;
    int a18;
    int b1c;
    unsigned flags;
    int i24;
    int i28;
    unsigned i2c;
    unsigned i30;
    float f34;
    float f38;
} SprP;

void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* gfx_drawSpriteEntryCallback 0x314E40, 2240 bytes */
/* desc: Draw-queue callback that draws an unrotated sprite whose texture is at most 256x256. */
void gfx_drawSpriteEntryCallback(void *arg)
{
    int x0, x1;
    int y0, y1;
    SprP *p = (SprP *)arg;
    int w;
    int fmt;
    float fx, fy;
    float f;
    unsigned sd0, sc0, sb0, sa0;
    int s8;
    unsigned h;
    int a;
    unsigned r, gg, b;
    int ca;
    int yy;
    long *d;
    long *q;
    long tex;
    int *bp;
    Tex *t;

    t = p->t;
    fx = p->x;
    fy = p->y;
    w = t->w;
    h = t->h;
    fmt = t->fmt;

    if (!(p->flags & 1)) {
        x0 = fx - p->a18 * p->f34;
        f = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        x1 = f;
        if ((float)x1 != f) {
            x1++;
        }
    } else {
        x1 = fx - p->a18 * p->f34;
        f = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        x0 = f;
        if ((float)x0 != f) {
            x0++;
        }
    }
    if (!(p->flags & 2)) {
        y0 = fy - p->b1c * p->f38;
        f = fy + p->f38 * (unsigned)(p->i30 - p->b1c);
        y1 = f;
        if ((float)y1 != f) {
            y1++;
        }
    } else {
        y1 = fy - p->b1c * p->f38;
        f = fy + p->f38 * (unsigned)(p->i30 - p->b1c);
        y0 = f;
        if ((float)y0 != f) {
            y0++;
        }
    }
    sd0 = p->i24 * 16 + 8;
    sc0 = (p->i24 + p->i2c) * 16;
    sb0 = p->i28 * 16 + 8;
    sa0 = (p->i28 + p->i30) * 16;
    a = (unsigned)(p->pk8 & 0xff000000) >> 24;
    r = (p->pk8 & 0xff0000) >> 16;
    gg = (p->pk8 & 0xff00) >> 8;
    b = p->pk8 & 0xff;
    a = (a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    gg = (int)(gg + 1) >> 1;
    b = (int)(b + 1) >> 1;
    s8 = 0;
    if (p->pkC & 0xffffff) {
        s8 = 3;
        ca = (p->pkC & 0xff0000) >> 16;
        a += ca >> 1;
    }

    if (t->data != g_1da4790) {
        if (fmt != 2) {
            FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, (short)w, (short)h);
            FUN_0010cee0(0);
            FUN_001017f0(g_70000060, t->data);
            FUN_00101150(0, 0);
        } else {
            FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, (short)w, (short)h);
            FUN_0010cee0(0);
            FUN_001017f0(g_70000060, t->data);
            FUN_00101150(0, 0);
        }
        g_1da4790 = t->data;
    }
    g_1dc0370 = (int *)g_700000d0;
    d = (long *)g_1dc0370;
    d[0] = 0x1000000000000004L;
    d[1] = 0xe;
    d[2] = 0;
    d[3] = 0x3f;
    q = (long *)(*(int *volatile *)&g_1dc0370 + 8);
    g_1dc0370 = (int *)q;
    if (fmt != 2) {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x213480;
        *q = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    } else {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x13480;
        *q = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    }
    q = (long *)g_1dc0370;
    q[1] = 6;
    q[2] = 0;
    q[3] = 0x14;
    q[4] = 5;
    q[5] = 8;
    q[6] = 0x60ab400000008001L;
    q[7] = 0x513513;
    *(g_1dc0370 += 16) = sd0;
    g_1dc0370[1] = sb0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    bp = g_1dc0370;
    g_1dc0370 = bp + 4;
    bp[4] = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    bp = g_1dc0370;
    g_1dc0370 = bp + 4;
    bp[4] = x0 * 16 + 0x6c00;
    if (g_9cb280) {
        yy = y0 * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000) & ~0xf;
    } else {
        yy = y0 * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    bp = g_1dc0370;
    g_1dc0370 = bp + 4;
    bp[4] = sc0;
    g_1dc0370[1] = sa0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    bp = g_1dc0370;
    g_1dc0370 = bp + 4;
    bp[4] = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    bp = g_1dc0370;
    g_1dc0370 = bp + 4;
    bp[4] = x1 * 16 + 0x6c00;
    if (g_9cb280) {
        yy = y1 * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000);
    } else {
        yy = y1 * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100) {
    }
}
