/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_70000190 g_70000190_shared_h
#define g_1da4790 g_1da4790_shared_h
#define g_70000060 g_70000060_shared_h
#define g_9cb280 g_9cb280_shared_h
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
#undef g_70000190
#undef g_1da4790
#undef g_70000060
#undef g_9cb280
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
} B312cb0;
#define s128_1A0F90 __int128
extern int *g_1dc0370;
extern int g_9be688;
extern int g_700000c0[];
extern int g_700000d0[];
extern int g_70000190[];
extern signed char *g_1da4790;
extern signed char g_70000060[];
extern volatile unsigned char g_9cb280;
int gfx_texSizeLog2(int);
void FUN_00101150(int, int);
void FUN_001014c8(void *, short, int, int, int, int, short, short);
void FUN_001017f0(void *, void *);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawImageTilesCallback(B312cb0 *);
static inline int scaleScreenY(unsigned int y)
{
    return g_9cb280 ? (((int)y - 0x8000) * 448 / 480 + 0x8000) & ~0xF : y;
}

/* gfx_drawImageTilesCallback 0x312CB0, 2272 bytes */
/* desc: Draw-queue callback that draws an image made of a grid of texture tiles with 8.8 fixed-point scale, flips and colour,
 * skipping tiles off screen. */
void gfx_drawImageTilesCallback(B312cb0 *p)
{
    unsigned int u1;
    unsigned int i;
    unsigned int b;
    int dx;
    M312cb0 *t;
    unsigned int v1;
    int a;
    int j;
    int x0;
    unsigned int ok;
    unsigned char *px;
    int size;
    unsigned long *d;
    unsigned int tw;
    int y;
    unsigned int cols;
    int dy;
    unsigned int rows;
    unsigned int r;
    int tfx;
    unsigned int g;
    unsigned int th;
    B312cb0 *s;
    int x;
    s = (B312cb0 *)((int)p + 0);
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
        dx = -dx;
        x += s->w;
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
    for (j = 0; j < rows; j++) {
        x = x0;
        for (i = 0; i < cols; i++) {
            ok = 1;
            if ((s->flip & 1) == 0) {
                if (x + dx < 0) {
                    ok = 0;
                }
                if (x > 640) {
                    ok = 0;
                }
            } else {
                if (x < 0) {
                    ok = 0;
                }
                if (x + dx > 640) {
                    ok = 0;
                }
            }
            if ((s->flip & 2) == 0) {
                if (y + dy < 0) {
                    ok = 0;
                }
                if (y > 480) {
                    ok = 0;
                }
            } else {
                if (y < 0) {
                    ok = 0;
                }
                if (y + dy > 480) {
                    ok = 0;
                }
            }
            if (ok) {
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
                d[6] = (unsigned long)0x8001 | (unsigned long)0x60AB4000 << 32;
                d[7] = 0x513513;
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
                g_1dc0370[0] = x * 16 + 0x6C00;
                g_1dc0370[1] = scaleScreenY((y) * 16 + 0x7100);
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
                g_1dc0370[0] = (x + dx) * 16 + 0x6C00;
                g_1dc0370[1] = g_9cb280
                                    ? (((int)((unsigned int)((y + dy) * 16) + 0x7100) - 0x8000) * 448 / 480 + 0x8000) & ~0xF
                                    : (y + dy) * 16 + 0x7100;
                g_1dc0370[2] = -0x57CD;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                *(s128_1A0F90 *)g_700000c0 = 0;
                g_700000c0[0] = 0x1000000C;
                *(s128_1A0F90 *)g_70000190 = 0;
                g_70000190[0] = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100)
                    ;
            }
            px += size;
            x += dx;
        }
        y += dy;
    }
}
