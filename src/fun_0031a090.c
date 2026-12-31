#define g_1dc0370 g_1dc0370_symbols_h
#define FUN_001014c8 FUN_001014c8_symbols_h
#include "symbols.h"
#undef g_1dc0370
#undef FUN_001014c8
void FUN_001014c8(void *p, short a, int b, int c, int d, int e, short f, short g);
extern int *g_1dc0370;   /* not volatile here, as in gfx_drawSpriteEntryCallback */

#pragma pack(1)
typedef struct {
    char pad;
    int v;
} Unal;
#pragma pack()

typedef struct {
    char pad0[0xc];
    int ofs;
    short w;
    short h;
    unsigned char cols;
    unsigned char rows;
    unsigned short trap;
    unsigned char fmt;
} Tex;

typedef struct {
    Tex *t;
    int pad4;
    int pk8;
    int pkC;
    int x;
    int y;
    int pad18;
    int pad1c;
    unsigned flags;
    int i24;
    int i28;
    int i2c;
    int i30;
    float f34;
    float f38;
} SprP;

void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

static inline int scrX(int x)
{
    return x * 16 + 0x6c00;
}

static inline int scrY(int y)
{
    return g_9cb280 ? ((int)(y * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000) & ~0xf : y * 16 + 0x7100;
}

/* gfx_drawSpriteTilesCallback 0x31A090, 2368 bytes */
/* desc: Draw-queue callback that draws a sprite made of a grid of texture tiles with float scale, flips and colour, skipping tiles
 * off screen. */
void gfx_drawSpriteTilesCallback(void *arg)
{
    unsigned tw;
    unsigned th;
    unsigned j;
    int x;
    int y;
    int ys;
    int w;
    int h;
    int size;
    unsigned i;
    int xs;
    char *data;
    SprP *p = (SprP *)arg;
    Tex *t;
    unsigned cols;
    unsigned rows;
    int a;
    unsigned r, gg, b;
    int ca;
    int s8;
    int vis;
    long *d;
    long *q;
    long tex;
    int *bp;
    int xx;

    t = p->t;
    cols = t->cols;
    rows = t->rows;
    w = t->w;
    h = t->h;
    data = (char *)t + t->ofs;
    xx = w * h;
    size = xx * 2;
    if (t->fmt == 2) {
        size = xx * 4;
    }
    if (t->trap) {
        ((Unal *)0)->v = 1;
    }
    xs = (unsigned)w * p->f34;
    tw = w * 16;
    x = p->x;
    if (p->flags & 1) {
        xs = -xs;
        x += p->i2c;
    }
    ys = (unsigned)h * p->f38;
    th = h * 16;
    y = p->y;
    if (p->flags & 2) {
        y += p->i30;
        ys = -ys;
    }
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

    for (j = 0; j < rows; j++) {
        xx = x;
        for (i = 0; i < cols; i++) {
            vis = 1;
            if (!(p->flags & 1)) {
                if (xx + xs < 0) {
                    vis = 0;
                }
                if (xx > 640) {
                    vis = 0;
                }
            } else {
                if (xx < 0) {
                    vis = 0;
                }
                if (xx + xs > 640) {
                    vis = 0;
                }
            }
            if (!(p->flags & 2)) {
                if (y + ys < 0) {
                    vis = 0;
                }
                if (y > 480) {
                    vis = 0;
                }
            } else {
                if (y < 0) {
                    vis = 0;
                }
                if (y + ys > 480) {
                    vis = 0;
                }
            }
            if (vis) {
                if (data != (char *)g_1da4790) {
                    if (t->fmt != 2) {
                        FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, w, h);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, data);
                        FUN_00101150(0, 0);
                    } else {
                        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, w, h);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, data);
                        FUN_00101150(0, 0);
                    }
                    g_1da4790 = (unsigned short *)data;
                }
                g_1dc0370 = (int *)g_700000d0;
                d = (long *)g_1dc0370;
                d[0] = 0x1000000000000004L;
                d[1] = 0xe;
                d[2] = 0;
                d[3] = 0x3f;
                q = (long *)(*(int *volatile *)&g_1dc0370 + 8);
                g_1dc0370 = (int *)q;
                if (t->fmt != 2) {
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
                *(g_1dc0370 += 16) = 8;
                g_1dc0370[1] = 8;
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
                bp[4] = scrX(xx);
                g_1dc0370[1] = scrY(y);
                g_1dc0370[2] = -22477;
                g_1dc0370[3] = 0;
                bp = g_1dc0370;
                g_1dc0370 = bp + 4;
                bp[4] = tw;
                g_1dc0370[1] = th;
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
                bp[4] = scrX(xx + xs);
                g_1dc0370[1] = g_9cb280 ? ((int)((y + ys) * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000) & ~0xf : (y + ys) * 16 + 0x7100u;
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
            data += size;
            xx += xs;
        }
        y += ys;
    }
}
