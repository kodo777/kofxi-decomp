/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_700001f0 g_700001f0_shared_h
#define g_1da4790 g_1da4790_shared_h
#define g_70000060 g_70000060_shared_h
#define g_9cb280 g_9cb280_shared_h
#define math_sinDeg math_sinDeg_shared_h
#define math_cosDeg math_cosDeg_shared_h
#define gfx_texSizeLog2 gfx_texSizeLog2_shared_h
#define FUN_001014c8 FUN_001014c8_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
#undef g_9be688
#undef g_700000c0
#undef g_700000d0
#undef g_700001f0
#undef g_1da4790
#undef g_70000060
#undef g_9cb280
#undef math_sinDeg
#undef math_cosDeg
#undef gfx_texSizeLog2
#undef FUN_001014c8
#undef FUN_00102810
#undef FUN_0010cee0

typedef struct {
    signed char q[0xC];
    int off;
    short w;
    short h;
    unsigned char cols;
    unsigned char rows;
    unsigned short k16;
    unsigned char psm;
} M312cb0;
typedef struct {
    M312cb0 *t;
    unsigned int col;
    int kC;
    int x;
    int y;
    int flip;
    int w;
    int h;
    unsigned int sx;
    unsigned int sy;
    int ang;
    int cx;
    int cy;
} B313590;
#define s128_1A0F90 __int128
extern int *g_1dc0370;
extern int g_9be688;
extern int g_700000c0[];
extern int g_700000d0[];
extern int g_700001f0[];
extern signed char *g_1da4790;
extern signed char g_70000060[];
extern volatile unsigned char g_9cb280;
float math_sinDeg(int);
float math_cosDeg(int);
int gfx_texSizeLog2(int);
void FUN_00101150(int, int);
void FUN_001014c8(void *, short, int, int, int, int, short, short);
void FUN_001017f0(void *, void *);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawImageTilesRotatedCallback(B313590 *);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* gfx_drawImageTilesRotatedCallback 0x313590, 3056 bytes */
/* desc: Draw-queue callback that draws an image made of a grid of texture tiles, each rotated by the entry's angle. */
void gfx_drawImageTilesRotatedCallback(B313590 *p)
{
    unsigned int u1;
    unsigned int v1;
    int i;
    int j;
    unsigned int x0;
    int y;
    int dx;
    int dy;
    int tw;
    int th;
    unsigned int size;
    int k;
    unsigned char *px;
    int a;
    int xs[4];
    int cx;
    unsigned int r;
    int ys[4];
    float sn;
    M312cb0 *t;
    unsigned int g;
    unsigned int rows;
    int tfx;
    unsigned int cols;
    int cy;
    unsigned long *d;
    unsigned int b;
    float cs;
    B313590 *s;
    int x;

    s = (B313590 *)((int)p + 0);
    t = s->t;
    cols = t->cols;
    rows = t->rows;
    tw = t->w;
    th = t->h;
    px = (unsigned char *)t + t->off;
    size = tw * th * 2;
    if (t->psm == 2) {
        size = tw * th * 4;
    }
    if (t->k16) {
        *(int *)1 = 1;
    }
    dx = (tw * s->sx) >> 8;
    u1 = tw * 16;
    x = s->x;
    if (s->flip & 1) {
        x += s->w;
        dx = -dx;
    }
    x0 = x;
    dy = (th * s->sy) >> 8;
    v1 = th * 16;
    y = s->y;
    if (s->flip & 2) {
        y += s->h;
        dy = -dy;
    }
    {
        int c = s->col;
        a = (c & 0xFF000000) >> 24;
        r = (c & 0xFF0000) >> 16;
        g = (c & 0xFF00) >> 8;
        b = c & 0xFF;
    }
    a = (int)(a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    g = (int)(g + 1) >> 1;
    b = (int)(b + 1) >> 1;
    tfx = 0;
    if (s->kC & 0xFFFFFF) {
        tfx = 3;
        {
            int k = (s->kC & 0xFF0000) >> 16;
            a += k >> 1;
        }
    }
    sn = math_sinDeg(s->ang);
    cs = math_cosDeg(s->ang);
    for (j = 0; j < rows; j++) {
        x = x0;
        for (i = 0; i < cols; i++) {
            xs[0] = xs[2] = x;
            xs[1] = xs[3] = x + dx;
            ys[0] = ys[1] = y;
            ys[2] = ys[3] = y + dy;
            cx = s->cx;
            cy = s->cy;
            for (k = 0; k < 4; k++) {
                int a, c;
                xs[k] = xs[k] - cx;
                ys[k] = ys[k] - cy;
                a = xs[k];
                c = ys[k];
                xs[k] = (int)(0.5 + (double)(a * cs - c * sn));
                ys[k] = (int)(0.5 + (double)(a * sn + c * cs));
                xs[k] += cx;
                ys[k] += cy;
            }

            if (px != (unsigned char *)g_1da4790) {
                if (t->psm != 2) {
                    FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, tw, th);
                    FUN_0010cee0(0);
                    FUN_001017f0(g_70000060, px);
                    FUN_00101150(0, 0);
                } else {
                    FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, tw, th);
                    FUN_0010cee0(0);
                    FUN_001017f0(g_70000060, px);
                    FUN_00101150(0, 0);
                }
                g_1da4790 = (signed char *)px;
            }
            px += size;
            g_1dc0370 = g_700000d0;
            d = (unsigned long *)g_1dc0370;
            d[0] = (unsigned long)4 | (unsigned long)0x10000000 << 32;
            d[1] = 0xE;
            d[2] = 0;
            d[3] = 0x3F;
            g_1dc0370 += 8;
            d = (unsigned long *)g_1dc0370;
            if (t->psm != 2) {
                d[0] = (unsigned long)0x3480 | (unsigned long)4 << 14 | (unsigned long)2 << 20 | (unsigned long)gfx_texSizeLog2(tw) << 26 |
                       (unsigned long)gfx_texSizeLog2(th) << 30 | (unsigned long)1 << 34 | (unsigned long)tfx << 35 | (unsigned long)0 << 37 | (unsigned long)0 << 51 |
                       (unsigned long)0 << 55 | (unsigned long)0 << 56 | (unsigned long)1 << 61;
            } else {
                d[0] = (unsigned long)0x3480 | (unsigned long)4 << 14 | (unsigned long)0 << 20 | (unsigned long)gfx_texSizeLog2(tw) << 26 |
                       (unsigned long)gfx_texSizeLog2(th) << 30 | (unsigned long)1 << 34 | (unsigned long)tfx << 35 | (unsigned long)0 << 37 | (unsigned long)0 << 51 |
                       (unsigned long)0 << 55 | (unsigned long)0 << 56 | (unsigned long)1 << 61;
            }
            d = (unsigned long *)g_1dc0370;
            d[1] = 6;
            d[2] = 0;
            d[3] = 0x14;
            d[4] = 5;
            d[5] = 8;
            d[6] = (unsigned long)0x8001 | (unsigned long)0xC0AA4000 << 32;
            d[7] = (unsigned long)0x5135 << 32 | 0x13513513;
            g_1dc0370 += 16;
            g_1dc0370[0] = 8;
            g_1dc0370[1] = 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = r;
            g_1dc0370[1] = g;
            g_1dc0370[2] = b;
            g_1dc0370[3] = a;
            g_1dc0370 += 4;
            g_1dc0370[0] = xs[0] * 16 + 0x6C00;
            g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)(ys[0] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[0] * 16 + 0x7100;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = u1;
            g_1dc0370[1] = 8;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = r;
            g_1dc0370[1] = g;
            g_1dc0370[2] = b;
            g_1dc0370[3] = a;
            g_1dc0370 += 4;
            g_1dc0370[0] = xs[1] * 16 + 0x6C00;
            g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)(ys[1] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[1] * 16 + 0x7100;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = 8;
            g_1dc0370[1] = v1;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = r;
            g_1dc0370[1] = g;
            g_1dc0370[2] = b;
            g_1dc0370[3] = a;
            g_1dc0370 += 4;
            g_1dc0370[0] = xs[2] * 16 + 0x6C00;
            g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)(ys[2] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[2] * 16 + 0x7100;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = u1;
            g_1dc0370[1] = v1;
            g_1dc0370[2] = 0;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            g_1dc0370[0] = r;
            g_1dc0370[1] = g;
            g_1dc0370[2] = b;
            g_1dc0370[3] = a;
            g_1dc0370 += 4;
            g_1dc0370[0] = xs[3] * 16 + 0x6C00;
            g_1dc0370[1] = g_9cb280 ? (((int)((unsigned int)(ys[3] * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                       : ys[3] * 16 + 0x7100;
            g_1dc0370[2] = -0x57CD;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            *(s128_1A0F90 *)g_700000c0 = 0;
            g_700000c0[0] = 0x10000012;
            *(s128_1A0F90 *)g_700001f0 = 0;
            g_700001f0[0] = 0x70000000;
            FUN_0010cee0(0);
            FUN_00102810(g_9be688, g_700000c0);
            while (EE_HW_R32(D2_CHCR) & 0x100)
                ;
            x += dx;
        }
        y += dy;
    }
}
