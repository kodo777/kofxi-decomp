/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dc0370 g_1dc0370_shared_h
#define g_9be688 g_9be688_shared_h
#define g_1da4794 g_1da4794_shared_h
#define g_1da4798 g_1da4798_shared_h
#define g_1da479c g_1da479c_shared_h
#define g_700000c0 g_700000c0_shared_h
#define g_700000d0 g_700000d0_shared_h
#define g_700001f0 g_700001f0_shared_h
#define g_1da4790 g_1da4790_shared_h
#define g_70000060 g_70000060_shared_h
#define g_9cb280 g_9cb280_shared_h
#define math_sinDeg math_sinDeg_shared_h
#define math_cosDeg math_cosDeg_shared_h
#define FUN_001014c8 FUN_001014c8_shared_h
#define FUN_00102810 FUN_00102810_shared_h
#define FUN_0010cee0 FUN_0010cee0_shared_h
#include "symbols.h"
#include "ee_hw.h"
#undef g_1dc0370
#undef g_9be688
#undef g_1da4794
#undef g_1da4798
#undef g_1da479c
#undef g_700000c0
#undef g_700000d0
#undef g_700001f0
#undef g_1da4790
#undef g_70000060
#undef g_9cb280
#undef math_sinDeg
#undef math_cosDeg
#undef FUN_001014c8
#undef FUN_00102810
#undef FUN_0010cee0

typedef struct {
    signed char q[0x18];
    unsigned char psm;
    signed char q1[3];
    unsigned short w;
    unsigned short h;
    signed char px[1];
} T313590;
typedef struct {
    T313590 *t;
    int pal;
    unsigned int col;
    int kC;
    int x;
    int y;
    int ox;
    int oy;
    int flip;
    int u;
    int v;
    unsigned int w;
    unsigned int h;
    float sx;
    float sy;
    int ang;
    int k40;
    signed char q[0xCC];
    unsigned int z;
    void (*fn)(void);
} S314e40;
#define s128_1A0F90 __int128
extern int *g_1dc0370;
extern int g_9be688;
extern int g_1da4794;
extern int g_1da4798;
extern int g_1da479c;
extern int g_700000c0[];
extern int g_700000d0[];
extern int g_700001f0[];
extern signed char *g_1da4790;
extern signed char g_70000060[];
extern volatile unsigned char g_9cb280;
float math_sinDeg(int);
float math_cosDeg(int);
void FUN_00101150(int, int);
void FUN_001014c8(void *, short, int, int, int, int, short, short);
void FUN_001017f0(void *, void *);
void FUN_00102810(int, void *);
void FUN_0010cee0(int);
void gfx_drawSpriteEntryRotatedPagedCallback(S314e40 *);

#ifdef __MWERKS__
/* dead-stripped stand-in: the original file compiled double code before this function, which changes its register allocation;
 * the linker dropped it as unreferenced (scripts/dstrip.py, docs/TOOLS.md "Dead-stripped functions") */
static int dstrip_isNegative(double x)
{
    return x < 0;
}
#endif

/* gfx_drawSpriteEntryRotatedPagedCallback 0x319010, 4224 bytes */
/* desc: Draw-queue callback that draws a rotated sprite from a large texture as 256x256 pages. */
void gfx_drawSpriteEntryRotatedPagedCallback(S314e40 *p)
{
    int x0;
    int xs[4];
    int ya;
    int x1;
    int tfx;
    int du1;
    float sn;
    int y0;
    int a;
    int i;
    int y1;
    float cs;
    unsigned int last;
    unsigned int th;
    int j;
    int v1;
    unsigned int g;
    float fx;
    float f;
    float fy;
    int dv0;
    unsigned long *d;
    int dv1;
    int xa;
    int k;
    int u1;
    signed char *px;
    unsigned int psm;
    int ys[4];
    int size;
    int du0;
    unsigned int tw;
    unsigned int rows;
    S314e40 *s;
    int xb;
    T313590 *t;
    unsigned int cols;
    unsigned int r;
    int u;
    unsigned int b;
    int v;
    int yb;
    s = (S314e40 *)(((int)p) + 0);
    t = s->t;
    fx = s->x;
    fy = s->y;
    tw = t->w;
    th = t->h;
    psm = t->psm;
    px = t->px;
    if ((s->flip & 1) == 0) {
        x0 = fx - (s->ox * s->sx);
        f = fx + (s->sx * (s->w - s->ox));
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    } else {
        x0 = fx - (s->ox * s->sx);
        f = fx + (s->sx * (s->w - s->ox));
        x1 = f;
        if (x1 != f) {
            x1++;
        }
    }
    if ((s->flip & 2) == 0) {
        y0 = fy - (s->oy * s->sy);
        f = fy + (s->sy * (s->h - s->oy));
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    } else {
        y0 = fy - (s->oy * s->sy);
        f = fy + (s->sy * (s->h - s->oy));
        y1 = f;
        if (y1 != f) {
            y1++;
        }
    }
    u = s->u;
    u1 = u + s->w;
    v = s->v;
    v1 = v + s->h;
    {
        int c = s->col;
        a = (c & 0xFF000000) >> 24;
        r = (c & 0xFF0000) >> 16;
        g = (c & 0xFF00) >> 8;
        b = c & 0xFF;
    }
    a = ((int)(a + 1)) >> 1;
    r = ((int)(r + 1)) >> 1;
    g = ((int)(g + 1)) >> 1;
    b = ((int)(b + 1)) >> 1;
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
    cols = tw >> 8;
    rows = th >> 8;
    size = 0x20000;
    if (psm == 2) {
        size = 0x40000;
    }
    for (j = 0; j < rows; j++) {
        for (i = 0; i < cols; i++) {
            yb = 1;
            if ((u1 < (i * 256)) || (u > ((i + 1) * 256))) {
                yb = 0;
            } else if ((v1 < (j * 256)) || (v > ((j + 1) * 256))) {
                yb = 0;
            }
            if (yb) {
                if (px != g_1da4790) {
                    if (psm != 2) {
                        FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, 0x100, 0x100);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, px);
                        FUN_00101150(0, 0);
                    } else {
                        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, 0x100, 0x100);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, px);
                        FUN_00101150(0, 0);
                    }
                    g_1da4790 = px;
                    g_1da4794 = 0;
                    g_1da4798 = 0;
                    g_1da479c = 0;
                }
                du0 = (u < (i * 256)) ? (0) : (u - (i * 256));
                dv0 = (v < (j * 256)) ? (0) : (v - (j * 256));
                du1 = (((i + 1) * 256) < u1) ? (0x100) : (u1 - (i * 256));
                dv1 = (v1 > ((j + 1) * 256)) ? (0x100) : (v1 - (j * 256));
                if ((s->flip & 1) == 0) {
                    xa = x0 + (s->sx * ((du0 + (i * 256)) - u));
                    xb = x0 + (s->sx * ((du1 + (i * 256)) - u));
                } else {
                    xa = x1 - (s->sx * ((du0 + (i * 256)) - u));
                    xb = x1 - (s->sx * ((du1 + (i * 256)) - u));
                }
                if ((s->flip & 2) == 0) {
                    ya = y0 + (s->sy * ((int)((dv0 + (j * 256)) - v)));
                    yb = y0 + (s->sy * ((int)((dv1 + (j * 256)) - v)));
                } else {
                    ya = y1 - (s->sy * ((int)((dv0 + (j * 256)) - v)));
                    yb = y1 - (s->sy * ((int)((dv1 + (j * 256)) - v)));
                }
                xs[0] = (xs[2] = xa);
                xs[1] = (xs[3] = xb);
                ys[0] = (ys[1] = ya);
                ys[2] = (ys[3] = yb);
                for (k = 0; k < 4; k++) {
                    int e;
                    int h;
                    xs[k] = xs[k] - fx;
                    ys[k] = ys[k] - fy;
                    e = xs[k];
                    h = ys[k];
                    xs[k] = (int)(0.5 + ((double)((e * cs) - (h * sn))));
                    ys[k] = (int)(0.5 + ((double)((e * sn) + (h * cs))));
                    xs[k] += fx;
                    ys[k] += fy;
                }
                g_1dc0370 = g_700000d0;
                d = (unsigned long *)g_1dc0370;
                d[0] = ((unsigned long)4) | (((unsigned long)0x10000000) << 32);
                d[1] = 0xE;
                d[2] = 0;
                d[3] = 0x3F;
                if (psm != 2) {
                    d[4] = ((((((((((((unsigned long)0x3480) | (((unsigned long)4) << 14)) | (((unsigned long)2) << 20)) | (((unsigned long)8) << 26)) |
                                  (((unsigned long)8) << 30)) |
                                 (((unsigned long)1) << 34)) |
                                (((unsigned long)tfx) << 35)) |
                               (((unsigned long)0) << 37)) |
                              (((unsigned long)0) << 51)) |
                             (((unsigned long)0) << 55)) |
                            (((unsigned long)0) << 56)) |
                           (((unsigned long)1) << 61);
                } else {
                    d[4] = ((((((((((((unsigned long)0x3480) | (((unsigned long)4) << 14)) | (((unsigned long)0) << 20)) | (((unsigned long)8) << 26)) |
                                  (((unsigned long)8) << 30)) |
                                 (((unsigned long)1) << 34)) |
                                (((unsigned long)tfx) << 35)) |
                               (((unsigned long)0) << 37)) |
                              (((unsigned long)0) << 51)) |
                             (((unsigned long)0) << 55)) |
                            (((unsigned long)0) << 56)) |
                           (((unsigned long)1) << 61);
                }
                ((unsigned long *)g_1dc0370)[5] = 6;
                ((unsigned long *)g_1dc0370)[6] = 0;
                ((unsigned long *)g_1dc0370)[7] = 0x14;
                ((unsigned long *)g_1dc0370)[8] = 5;
                ((unsigned long *)g_1dc0370)[9] = 8;
                ((unsigned long *)g_1dc0370)[10] = ((unsigned long)0x8001) | (((unsigned long)0xC0AA4000) << 32);
                ((unsigned long *)g_1dc0370)[11] = (((unsigned long)0x5135) << 32) | 0x13513513;
                g_1dc0370 += 24;
                g_1dc0370[0] = (du0 * 16) + 8;
                g_1dc0370[1] = (dv0 * 16) + 8;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                g_1dc0370 += 4;
                g_1dc0370[0] = (xs[0] * 16) + 0x6C00;
                g_1dc0370[1] =
                    (g_9cb280)
                        ? (((((((int)(((unsigned int)(ys[0] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[0] * 16) + 0x7100);
                g_1dc0370[2] = -0x57CD;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = du1 * 16;
                g_1dc0370[1] = dv0 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                g_1dc0370 += 4;
                g_1dc0370[0] = (xs[1] * 16) + 0x6C00;
                g_1dc0370[1] =
                    (g_9cb280)
                        ? (((((((int)(((unsigned int)(ys[1] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[1] * 16) + 0x7100);
                g_1dc0370[2] = -0x57CD;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = du0 * 16;
                g_1dc0370[1] = dv1 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                g_1dc0370 += 4;
                g_1dc0370[0] = (xs[2] * 16) + 0x6C00;
                g_1dc0370[1] =
                    (g_9cb280)
                        ? (((((((int)(((unsigned int)(ys[2] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[2] * 16) + 0x7100);
                g_1dc0370[2] = -0x57CD;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = du1 * 16;
                g_1dc0370[1] = dv1 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_1dc0370[0] = r;
                g_1dc0370[1] = g;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                g_1dc0370 += 4;
                g_1dc0370[0] = (xs[3] * 16) + 0x6C00;
                g_1dc0370[1] =
                    (g_9cb280)
                        ? (((((((int)(((unsigned int)(ys[3] * 16)) + 0x7100)) - 0x8000) * 448) / 480) + 0x8000) & (~0xF))
                        : ((ys[3] * 16) + 0x7100);
                g_1dc0370[2] = -0x57CD;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                *((s128_1A0F90 *)g_700000c0) = 0;
                g_700000c0[0] = 0x10000012;
                *((s128_1A0F90 *)g_700001f0) = 0;
                g_700001f0[0] = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100)
                    ;
            }
            px += size;
        }
    }
}
