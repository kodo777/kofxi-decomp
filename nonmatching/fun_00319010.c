/* NON-MATCHING best attempt: best 97.4% (size 4216, frame 0x280 and instruction sequence shape exact, 3 checks, 137 differing words in explain). FIXED: (1) void *arg with p declared after step gives slot 0x1fc; (2) r,gg,b unsigned, extracted first then halved in place, give the sw color slots; (3) tile test inline with int r = 1 cleared by if/else-if, args i,j; (4) bumps as bp = g; g = bp + 4; bp[4] = x clear the register rotation of the packet's second half (first bump stays *(g += 24)); (5) q reloaded through *(int *volatile *)&g_1dc0370 (or no q local) gives the length and header order; (6) v < j*256 and ve > (j+1)*256 operand order; (7) GIF tag stored as *(unsigned long *)&q[10] = (unsigned __int128)0x..UL keeps pcpyld (plain q[10] = folds it). LEFT: u,ue,v,ve spill as sw/lw, target sq/lq in slots 0x160..0x130 after fmt (that moves the other slots by 0x40), and temps get a0/a1 where the target has a2/a3 in the loop head and the sx/sy block. Only d = g_700000d0; g = d; with a plain q = g gave sq for u..ve, but then p loses its local slot, r,gg,b turn sq too and the reload is lost. No effect on u..ve: unsigned, register, inner-scope initialised, declared last or reversed, open-coded or early-return tile test, signed i*256, p as the parameter; long gives sq but adds 64 words; __int128 does not compile. Not tried: colorsolve, permuter on this version, pragmas, drawing body as an inline taking u,ue,v,ve */
#define g_1dc0370 g_1dc0370_symbols_h
#include "symbols.h"
#undef g_1dc0370
extern int *g_1dc0370;   /* not volatile here, as in FUN_00315700 */

typedef struct {
    char pad0[0x18];
    unsigned char fmt;
    char pad19[3];
    unsigned short w;
    unsigned short h;
    char data[1];
} Tex319;

typedef struct {
    Tex319 *t;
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
    int angle;
} Spr319;

float math_sinDeg(int);
float math_cosDeg(int);
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

#define GSY(y) ((int)((y) * 16 + 0x7100 - 0x8000u) * 448 / 480 + 0x8000)

/* the value is computed before the pointer is bumped (as in FUN_00314e40) */
#define BUMP(n, x) (bp = g_1dc0370, g_1dc0370 = bp + (n), bp[n] = (x))

static inline int visible(int u0, int u1, int v0, int v1, unsigned i, unsigned j)
{
    int r = 1;

    if (u1 < (int)(i * 256) || u0 > (int)((i + 1) * 256))
        r = 0;
    else if (v1 < (int)(j * 256) || v0 > (int)((j + 1) * 256))
        r = 0;
    return r;
}

/* FUN_00319010 0x319010, 4224 bytes */
void FUN_00319010(void *arg)
{
    int xs[4];
    int ys[4];
    int x0, x1;
    int y0, y1;
    unsigned j;
    unsigned step;
    Spr319 *p = (Spr319 *)arg;
    int a;
    unsigned r, gg, b;
    float sn, cs;
    float fx, fy;
    float f;
    int k;
    int ca;
    unsigned nx, ny;
    unsigned i;
    int u, ue, v, ve;
    int n;
    char *tex;
    unsigned w, h;
    int fmt;
    Tex319 *t;

    t = p->t;
    fx = p->x;
    fy = p->y;
    w = t->w;
    h = t->h;
    tex = t->data;
    fmt = t->fmt;

    if (!(p->flags & 1)) {
        x0 = fx - p->a18 * p->f34;
        f = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        x1 = f;
        if ((float)x1 != f) {
            x1++;
        }
    } else {
        x0 = fx - p->a18 * p->f34;
        f = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        x1 = f;
        if ((float)x1 != f) {
            x1++;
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
        y0 = fy - p->b1c * p->f38;
        f = fy + p->f38 * (unsigned)(p->i30 - p->b1c);
        y1 = f;
        if ((float)y1 != f) {
            y1++;
        }
    }
    u = p->i24;
    ue = u + p->i2c;
    v = p->i28;
    ve = v + p->i30;
    a = (unsigned)(p->pk8 & 0xff000000) >> 24;
    r = (p->pk8 & 0xff0000) >> 16;
    gg = (p->pk8 & 0xff00) >> 8;
    b = p->pk8 & 0xff;
    a = (a + 1) >> 1;
    r = (int)(r + 1) >> 1;
    gg = (int)(gg + 1) >> 1;
    b = (int)(b + 1) >> 1;
    k = 0;
    if (p->pkC & 0xffffff) {
        k = 3;
        ca = (p->pkC & 0xff0000) >> 16;
        a += ca >> 1;
    }

    sn = math_sinDeg(p->angle);
    cs = math_cosDeg(p->angle);
    ny = h >> 8;
    nx = w >> 8;
    step = 0x20000;
    if (fmt == 2)
        step = 0x40000;
    for (j = 0; j < ny; j++) {
        for (i = 0; i < nx; i++, tex += step) {
            if (visible(u, ue, v, ve, i, j)) {
                int a0, c, a3, t2;
                int sx0, sx1, sy0, sy1;
                int dx, dy;
                long *d;
                long *q;
                int *bp;

                if ((unsigned short *)tex != g_1da4790) {
                    if (fmt != 2) {
                        FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, 256, 256);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, tex);
                        FUN_00101150(0, 0);
                    } else {
                        FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, 256, 256);
                        FUN_0010cee0(0);
                        FUN_001017f0(g_70000060, tex);
                        FUN_00101150(0, 0);
                    }
                    g_1da4790 = (unsigned short *)tex;
                    g_1da4794 = 0;
                    g_1da4798 = 0;
                    g_1da479c = 0;
                }
                a0 = (int)(i * 256) > u ? 0 : u - i * 256;
                c = v < (int)(j * 256) ? 0 : v - j * 256;
                a3 = (int)((i + 1) * 256) < ue ? 256 : ue - i * 256;
                t2 = ve > (int)((j + 1) * 256) ? 256 : ve - j * 256;
                if (!(p->flags & 1)) {
                    sx0 = (float)x0 + p->f34 * (float)(int)(a0 + i * 256 - u);
                    sx1 = (float)x0 + p->f34 * (float)(int)(a3 + i * 256 - u);
                } else {
                    sx0 = (float)x1 - p->f34 * (float)(int)(a0 + i * 256 - u);
                    sx1 = (float)x1 - p->f34 * (float)(int)(a3 + i * 256 - u);
                }
                if (!(p->flags & 2)) {
                    sy0 = (float)y0 + p->f38 * (float)(int)(c + j * 256 - v);
                    sy1 = (float)y0 + p->f38 * (float)(int)(t2 + j * 256 - v);
                } else {
                    sy0 = (float)y1 - p->f38 * (float)(int)(c + j * 256 - v);
                    sy1 = (float)y1 - p->f38 * (float)(int)(t2 + j * 256 - v);
                }
                xs[0] = xs[2] = sx0;
                xs[1] = xs[3] = sx1;
                ys[0] = ys[1] = sy0;
                ys[2] = ys[3] = sy1;
                for (n = 0; n < 4; n++) {
                    xs[n] -= fx;
                    ys[n] -= fy;
                    dx = xs[n];
                    dy = ys[n];
                    xs[n] = (unsigned)(dx * cs - dy * sn + 0.5);
                    ys[n] = (unsigned)(dx * sn + dy * cs + 0.5);
                    xs[n] += fx;
                    ys[n] += fy;
                }

                g_1dc0370 = (int *)g_700000d0;
                d = (long *)g_1dc0370;
                d[0] = 0x1000000000000004L;
                d[1] = 0xe;
                d[2] = 0;
                d[3] = 0x3f;
                if (fmt != 2) {
                    d[4] = ((long)k << 35) | 0x2000000620213480L;
                } else {
                    d[4] = ((long)k << 35) | 0x2000000620013480L;
                }
                q = (long *)(*(int *volatile *)&g_1dc0370);
                q[5] = 6;
                q[6] = 0;
                q[7] = 0x14;
                q[8] = 5;
                q[9] = 8;
                *(unsigned long *)&q[10] = (unsigned __int128)0xc0aa400000008001UL;
                q[11] = 0x513513513513L;
                *(g_1dc0370 += 24) = a0 * 16 + 8;
                g_1dc0370[1] = c * 16 + 8;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = gg;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, xs[0] * 16 + 0x6c00);
                g_1dc0370[1] = g_9cb280 ? GSY(ys[0]) & ~0xf : ys[0] * 16 + 0x7100;
                g_1dc0370[2] = -22477;
                g_1dc0370[3] = 0;
                BUMP(4, a3 * 16);
                g_1dc0370[1] = c * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = gg;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, xs[1] * 16 + 0x6c00);
                g_1dc0370[1] = g_9cb280 ? GSY(ys[1]) & ~0xf : ys[1] * 16 + 0x7100;
                g_1dc0370[2] = -22477;
                g_1dc0370[3] = 0;
                BUMP(4, a0 * 16);
                g_1dc0370[1] = t2 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = gg;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, xs[2] * 16 + 0x6c00);
                g_1dc0370[1] = g_9cb280 ? GSY(ys[2]) & ~0xf : ys[2] * 16 + 0x7100;
                g_1dc0370[2] = -22477;
                g_1dc0370[3] = 0;
                BUMP(4, a3 * 16);
                g_1dc0370[1] = t2 * 16;
                g_1dc0370[2] = 0;
                g_1dc0370[3] = 0;
                BUMP(4, r);
                g_1dc0370[1] = gg;
                g_1dc0370[2] = b;
                g_1dc0370[3] = a;
                BUMP(4, xs[3] * 16 + 0x6c00);
                g_1dc0370[1] = g_9cb280 ? GSY(ys[3]) & ~0xf : ys[3] * 16 + 0x7100;
                g_1dc0370[2] = -22477;
                g_1dc0370[3] = 0;
                g_1dc0370 += 4;
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 0x10000012;
                g_700001f0 = 0;
                *(int *)&g_700001f0 = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (g_1000a000 & 0x100) {
                }
            }
        }
    }
}
