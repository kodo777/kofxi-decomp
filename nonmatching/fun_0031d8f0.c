/* NON-MATCHING best attempt: best 85.8%: tail now same size (1688 bytes) using symbol stores 'g_70000190 = 0; *(int *)&g_70000190 = 0x70000000; g_1dc0370 += 4; g_700000c0 = 0; *(int *)&g_700000c0 = 0x1000000c;' (literal value, g+=4 moved between the pairs: 85.0->85.8%). Now ours emits the c0 pair, lw g, then the 190 pair: the reverse of target (190 pair, lw g, c0 pair): next try writing the c0 pair first in source (c0; g+=4; 190). volatile literal pointers do not split the shared lui 0x7000 (no change). Rest is register colouring (fy/fx lwc1 order, header GIF p[] sd regs s0-s2). */
#include "symbols.h"
#include "ee_hw.h"

extern void FUN_0010cee0();

typedef struct {
    int p0, p4, p8;
    unsigned int pc;
    int p10;
    int p14, p18;
    int p1c, p20;
    unsigned int p24;
    int p28, p2c, p30, p34;
    float p38, p3c;
} T31d8;

/* FUN_0031d8f0 0x31D8F0, 1696 bytes */
void FUN_0031d8f0(T31d8 *a)
{
    float fy = a->p18;
    float fx = a->p14;
    unsigned int fl = a->p24;
    long long *p;
    int ty;
    int sx0, sx1;
    int u0, v0, u1, v1;
    int c0, c1, c2, c3;
    int t5;
    float f;
    int x0, x1, y0, y1;

    if (!(fl & 1)) {
        x0 = fx - a->p1c * a->p38;
        f = fx + (unsigned int)(a->p30 - a->p1c) * a->p38;
        x1 = f;
        if ((float)x1 != f)
            x1 += 1;
    } else {
        x1 = fx - (unsigned int)(a->p30 - a->p1c) * a->p38;
        f = fx + a->p1c * a->p38;
        x0 = f;
        if ((float)x0 != f)
            x0 += 1;
    }
    if (!(fl & 2)) {
        y0 = fy - a->p20 * a->p3c;
        f = fy + (unsigned int)(a->p34 - a->p20) * a->p3c;
        y1 = f;
        if ((float)y1 != f)
            y1 += 1;
    } else {
        y1 = fy - (unsigned int)(a->p34 - a->p20) * a->p3c;
        f = fy + a->p20 * a->p3c;
        y0 = f;
        if ((float)y0 != f)
            y0 += 1;
    }
    u0 = a->p28 * 16 + 8;
    v0 = a->p2c * 16 + 8;
    u1 = (a->p28 + a->p30) * 16;
    v1 = (a->p2c + a->p34) * 16;
    t5 = 0;
    c3 = ((a->pc & 0xff000000) >> 24) + 1 >> 1;
    c2 = ((int)(a->pc & 0xff0000) >> 16) + 1 >> 1;
    c1 = ((int)(a->pc & 0xff00) >> 8) + 1 >> 1;
    c0 = (a->pc & 0xff) + 1 >> 1;
    if (((unsigned long long)((long long)a->p10 << 40) >> 40) != 0) {
        int g;
        t5 = 3;
        g = (a->p10 & 0xff0000) >> 16;
        c3 += g >> 1;
    }
    p = (long long *)g_700000d0;
    g_1dc0370 = (int *)p;
    p[0] = 4LL | (0x10000000LL << 32);
    p[1] = 14;
    p[2] = 0;
    p[3] = 63;
    p[4] = ((long long)t5 << 35) | 0x21423ea0LL | (0x2017e406LL << 32);
    p[5] = 6;
    p[6] = 0;
    p[7] = 20;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x8001LL | (0x60ab4000LL << 32);
    p[11] = 0x513513LL;
    sx0 = x0 * 16 + 27648;
    {
        int *q;
        q = g_1dc0370; g_1dc0370 = q + 24; q[24] = u0;
        g_1dc0370[1] = v0;
        g_1dc0370[2] = 0;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = c2;
        g_1dc0370[1] = c1;
        g_1dc0370[2] = c0;
        g_1dc0370[3] = c3;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = sx0;
        if (g_9cb280) {
            ty = y0 * 16 + 0x7100;
            ty = (((ty - 0x8000) * 448) / 480 + 0x8000) & ~0xf;
        } else
            ty = y0 * 16 + 0x7100;
        sx1 = x1 * 16 + 27648;
        g_1dc0370[1] = ty;
        g_1dc0370[2] = -22477;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = u1;
        g_1dc0370[1] = v1;
        g_1dc0370[2] = 0;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = c2;
        g_1dc0370[1] = c1;
        g_1dc0370[2] = c0;
        g_1dc0370[3] = c3;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = sx1;
        if (g_9cb280) {
            ty = y1 * 16 + 0x7100;
            ty = (((ty - 0x8000) * 448) / 480 + 0x8000) & ~0xf;
        } else
            ty = y1 * 16 + 0x7100;
        g_1dc0370[1] = ty;
        g_1dc0370[2] = -22477;
        g_1dc0370[3] = 0;
    }
    g_70000190 = 0;
    *(int *)&g_70000190 = 0x70000000;
    g_1dc0370 += 4;
    g_700000c0 = 0;
    *(int *)&g_700000c0 = 0x1000000c;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_700000c0);
    while (EE_HW_R32(D2_CHCR) & 0x100) ;
}
