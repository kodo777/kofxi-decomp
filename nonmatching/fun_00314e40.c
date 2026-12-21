/* NON-MATCHING best attempt: best 87.4%: float/ceil section and GIF stores match; remaining: tex pointer temp n72 (p->t) is coloured first and gets s0 instead of s5 (declaration order of locals did not move it), u0/u1 top-byte order (target computes (v&0xff0000)>>16 before the top-byte sum), 4 words missing near the s8/pkC unsigned-long mask and g_1dc0370 volatile bump forms (*(g_1dc0370 += n) = x gives separate lui per access; target keeps one). Tried: int vs unsigned for fmt/w/h/u1..v1 (unsigned u1,v0,v1 fixed the sq->sw spills), declaration-order permutations. */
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
} SprP;

void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_00314e40 0x314E40, 2240 bytes */
void FUN_00314e40(SprP *p)
{
    int s8;
    int x1, x0;
    int y0, y1;
    int w, h;
    int u0;
    int fmt;
    float fx, fy;
    int sd0, sc0, sb0, sa0;
    unsigned u1, v0, v1;
    long *r;
    long *q;
    long tex;
    Tex *t;

    t = p->t;
    fmt = t->fmt;
    w = t->w;
    h = t->h;
    fx = p->x;
    fy = p->y;

    if (!(p->flags & 1)) {
        x0 = fx - p->a18 * p->f34;
        x1 = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        if ((float)x1 != fx + p->f34 * (unsigned)(p->i2c - p->a18)) {
            x1++;
        }
    } else {
        x1 = fx - p->a18 * p->f34;
        x0 = fx + p->f34 * (unsigned)(p->i2c - p->a18);
        if ((float)x0 != fx + p->f34 * (unsigned)(p->i2c - p->a18)) {
            x0++;
        }
    }
    if (!(p->flags & 2)) {
        y0 = fy - p->b1c * p->f38;
        y1 = fy + p->f38 * (unsigned)(p->i30 - p->b1c);
        if ((float)y1 != fy + p->f38 * (unsigned)(p->i30 - p->b1c)) {
            y1++;
        }
    } else {
        y1 = fy - p->b1c * p->f38;
        y0 = fy + p->f38 * (unsigned)(p->i30 - p->b1c);
        if ((float)y0 != fy + p->f38 * (unsigned)(p->i30 - p->b1c)) {
            y0++;
        }
    }
    sd0 = p->i24 * 16 + 8;
    sc0 = (p->i24 + p->i2c) * 16;
    sb0 = p->i28 * 16 + 8;
    sa0 = (p->i28 + p->i30) * 16;
    u0 = (int)(((p->pk8 & 0xff000000) >> 24) + 1) >> 1;
    u1 = (((int)(p->pk8 & 0xff0000) >> 16) + 1) >> 1;
    v0 = (((int)(p->pk8 & 0xff00) >> 8) + 1) >> 1;
    v1 = (int)((p->pk8 & 0xff) + 1) >> 1;
    s8 = 0;
    if ((((unsigned long)p->pkC << 40) >> 40) != 0) {
        s8 = 3;
        u0 += ((int)(p->pkC & 0xff0000) >> 16) >> 1;
    }
    if (t->data != g_1da4790) {
        if (fmt == 2) {
            FUN_001014c8(g_70000060, 0x3480, 4, 0, 0, 0, (short)w, (short)h);
            FUN_0010cee0(0);
            FUN_001017f0(g_70000060, t->data);
            FUN_00101150(0, 0);
        } else {
            FUN_001014c8(g_70000060, 0x3480, 4, 2, 0, 0, (short)w, (short)h);
            FUN_0010cee0(0);
            FUN_001017f0(g_70000060, t->data);
            FUN_00101150(0, 0);
        }
        g_1da4790 = t->data;
    }
    r = (long *)g_700000d0;
    g_1dc0370 = (int *)r;
    r[0] = 0x1000000000000004L;
    r[1] = 0xe;
    r[2] = 0;
    r[3] = 0x3f;
    q = (long *)(g_1dc0370 += 8);
    if (fmt == 2) {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x13480;
        tex = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    } else {
        tex = ((long)gfx_texSizeLog2(w) << 26) | 0x213480;
        tex = ((long)s8 << 35) | (tex | ((long)gfx_texSizeLog2(h) << 30) | (4L << 32)) | (0x20000000L << 32);
    }
    *q = tex;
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
    *(g_1dc0370 += 4) = u0;
    g_1dc0370[1] = u1;
    g_1dc0370[2] = v0;
    g_1dc0370[3] = v1;
    *(g_1dc0370 += 4) = x0 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? ((((y0 * 16 + 0x7100) - 0x8000) * 0x1c0) / 480 + 0x8000) & ~0xf : y0 * 16 + 0x7100;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = sc0;
    g_1dc0370[1] = sa0;
    g_1dc0370[2] = 0;
    g_1dc0370[3] = 0;
    *(g_1dc0370 += 4) = u0;
    g_1dc0370[1] = u1;
    g_1dc0370[2] = v0;
    g_1dc0370[3] = v1;
    *(g_1dc0370 += 4) = x1 * 16 + 0x6c00;
    g_1dc0370[1] = g_9cb280 ? ((((y1 * 16 + 0x7100) - 0x8000) * 0x1c0) / 480 + 0x8000) : y1 * 16 + 0x7100;
    g_1dc0370[2] = -22477;
    g_1dc0370[3] = 0;
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    g_1dc0370 += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (g_1000a000 & 0x100) {
    }
}
