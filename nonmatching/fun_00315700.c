/* NON-MATCHING best attempt: best 91.6%: frame, spill slots and draw logic match. Left: p/x0 swap s3/s4 (n32 p must be coloured before x0; a local copy of p did not help); colour temps in the rgba (+1)>>1 block; loop (dx,dy) conversion order; s8 flag delay slot (if/else gives beqzl, 's8=0; if' gives beqz with sw in the slot but wrong order before slot fix); scratchpad tag stores reordered (sq,sq,sw,sw vs sq,sw,lw,sq,sw; volatile cast did not help). Found: rotation casts are (unsigned)(double) (dptoul); Y scale must be if/else with 'y -= 0x8000' on its own line, else constants fold; decl order sd0,sc0,sb0,sa0,s8,h,r,g,b gives the target spill slots; 'ca' temp keeps the two sra shifts. */
#include "symbols.h"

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
    unsigned pk8;
    unsigned pkC;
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
} SprP;

float math_sinDeg(int);
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_00315700 0x315700, 3184 bytes */
void FUN_00315700(SprP *p)
{
    int x1, x0;
    int y0, y1;
    int w;
    int fmt;
    float fx, fy;
    float f, g;
    float sn, cs;
    int i;
    int dx, dy;
    int xs[4];
    int ys[4];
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
    Tex *t;

    t = p->t;
    fx = p->x;
    fy = p->y;
    h = t->h;
    w = t->w;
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
        x0 = g;
        if ((float)x0 != g) {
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
        y1 = fy + p->b1c * p->f38;
        f = fy - p->f38 * (unsigned)(p->i30 - p->b1c);
        y0 = f;
        if ((float)y0 != f) {
            y0++;
        }
    }
    sd0 = p->i24 * 16 + 8;
    sc0 = (p->i24 + p->i2c) * 16;
    sb0 = p->i28 * 16 + 8;
    sa0 = (p->i28 + p->i30) * 16;
    a = (int)(((p->pk8 & 0xff000000) >> 24) + 1) >> 1;
    r = (((int)(p->pk8 & 0xff0000) >> 16) + 1) >> 1;
    gg = (((int)(p->pk8 & 0xff00) >> 8) + 1) >> 1;
    b = (int)((p->pk8 & 0xff) + 1) >> 1;
    if ((((unsigned long)p->pkC << 40) >> 40) != 0) {
        s8 = 3;
        ca = (int)(p->pkC & 0xff0000) >> 16;
        a += ca >> 1;
    } else {
        s8 = 0;
    }

    sn = math_sinDeg(p->angle);
    cs = math_cosDeg(p->angle);
    xs[0] = xs[2] = x0;
    xs[1] = xs[3] = x1;
    ys[0] = ys[1] = y0;
    ys[2] = ys[3] = y1;
    for (i = 0; i < 4; i++) {
        dx = xs[i] - fx;
        dy = ys[i] - fy;
        xs[i] = dx;
        ys[i] = dy;
        xs[i] = (unsigned)(dx * cs - dy * sn + 0.5);
        ys[i] = (unsigned)(dy * cs + dx * sn + 0.5);
        xs[i] = xs[i] + fx;
        ys[i] = ys[i] + fy;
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
    d = (long *)g_700000d0;
    g_1dc0370 = (int *)d;
    d[0] = 0x1000000000000004L;
    d[1] = 0xe;
    d[2] = 0;
    d[3] = 0x3f;
    q = (long *)(g_1dc0370 += 8);
    if (fmt != 2) {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x213480;
        tex = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    } else {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x13480;
        tex = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    }
    *q = tex;
    q = (long *)g_1dc0370;
    q[1] = 6;
    q[2] = 0;
    q[3] = 0x14;
    q[4] = 5;
    q[5] = 8;
    q[6] = (unsigned __int128)0xc0aa400000008001UL;
    q[7] = 0x513513513513L;
    *(g_1dc0370 += 16) = sd0;
    g_1dc0370[1] = sb0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    *(g_1dc0370 += 4) = xs[0] * 16 + 0x6c00;
    if (g_9cb280) {
        yy = ys[0] * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000) & ~0xf;
    } else {
        yy = ys[0] * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = sc0;
    g_1dc0370[1] = sb0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    *(g_1dc0370 += 4) = xs[1] * 16 + 0x6c00;
    if (g_9cb280) {
        yy = ys[1] * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000);
    } else {
        yy = ys[1] * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = sd0;
    g_1dc0370[1] = sa0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    *(g_1dc0370 += 4) = xs[2] * 16 + 0x6c00;
    if (g_9cb280) {
        yy = ys[2] * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000);
    } else {
        yy = ys[2] * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = sc0;
    g_1dc0370[1] = sa0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = r;
    g_1dc0370[1] = gg;
    g_1dc0370[2] = b;
    g_1dc0370[3] = a;
    *(g_1dc0370 += 4) = xs[3] * 16 + 0x6c00;
    if (g_9cb280) {
        yy = ys[3] * 16 + 0x7100;
        yy -= 0x8000;
        yy = (yy * 448 / 480 + 0x8000);
    } else {
        yy = ys[3] * 16 + 0x7100;
    }
    g_1dc0370[1] = yy;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    g_700001f0 = 0;
    *(int *)&g_700001f0 = 0x70000000;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x10000012;
    g_1dc0370 += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100) {
    }
}
