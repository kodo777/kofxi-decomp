/* NON-MATCHING best attempt: best 70.6%: GS sprite packet writer, only reg allocation differs (target a3/t9/t8/t7/t6 vs ours a2/t4/a7/a5/a4); p14/p18 are int hoisted to float locals; tried hoisting flags/other field locals, no change */
#include "symbols.h"

extern void FUN_0010cee0();

typedef struct {
    int p0, p4, p8;
    unsigned int pc;
    unsigned int p10;
    int p14, p18;
    int p1c, p20;
    unsigned int p24;
    int p28, p2c, p30, p34;
    float p38, p3c;
} T31d8;

/* FUN_0031d8f0 0x31D8F0, 1696 bytes */
void FUN_0031d8f0(T31d8 *a)
{
    int x0, x1, y0, y1;
    float f;
    long long t5;
    int c0, c1, c2, c3;
    int ty;
    int ty2;
    unsigned int fl = a->p24;
    float fx = a->p14;
    float fy = a->p18;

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
    t5 = 0;
    c3 = ((a->pc >> 24) + 1) >> 1;
    c2 = (((int)(a->pc & 0xff0000) >> 16) + 1) >> 1;
    c1 = (((int)(a->pc & 0xff00) >> 8) + 1) >> 1;
    c0 = ((a->pc & 0xff) + 1) >> 1;
    if (((unsigned long long)((long long)a->p10 << 40) >> 40) != 0) {
        t5 = 3;
        c3 += ((int)(a->p10 & 0xff0000) >> 16) >> 1;
    }
    g_1dc0370 = (int *)g_700000d0;
    *(long long *)g_700000d0 = 4LL | (0x10000000LL << 32);
    *(long long *)(g_700000d0 + 8) = 14;
    *(long long *)(g_700000d0 + 16) = 0;
    *(long long *)(g_700000d0 + 24) = 63;
    *(long long *)(g_700000d0 + 32) = (t5 << 35) | 0x21423ea0LL | (0x2017e406LL << 32);
    *(long long *)(g_700000d0 + 40) = 6;
    *(long long *)(g_700000d0 + 48) = 0;
    *(long long *)(g_700000d0 + 56) = 20;
    *(long long *)(g_700000d0 + 64) = 5;
    *(long long *)(g_700000d0 + 72) = 8;
    *(long long *)(g_700000d0 + 80) = 0x8001LL | (0x60ab4000LL << 32);
    *(long long *)(g_700000d0 + 88) = 0x513513LL;
    {
        int *q;
        q = g_1dc0370; g_1dc0370 = q + 24; q[24] = a->p28 * 16 + 8;
        g_1dc0370[1] = a->p2c * 16 + 8;
        g_1dc0370[2] = 0;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = c2;
        g_1dc0370[1] = c1;
        g_1dc0370[2] = c0;
        g_1dc0370[3] = c3;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x0 * 16 + 27648;
        ty = y0 * 16 + 0x7100;
        if (g_9cb280)
            ty = (((ty - 0x8000) * 448) / 480 + 0x8000) & ~0xf;
        g_1dc0370[1] = ty;
        g_1dc0370[2] = -22477;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = (a->p28 + a->p30) * 16;
        g_1dc0370[1] = (a->p2c + a->p34) * 16;
        g_1dc0370[2] = 0;
        g_1dc0370[3] = 0;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = c2;
        g_1dc0370[1] = c1;
        g_1dc0370[2] = c0;
        g_1dc0370[3] = c3;
        q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x1 * 16 + 27648;
        ty2 = y1 * 16 + 0x7100;
        if (g_9cb280)
            ty2 = (((ty2 - 0x8000) * 448) / 480 + 0x8000) & ~0xf;
        g_1dc0370[1] = ty2;
        g_1dc0370[2] = -22477;
        g_1dc0370[3] = 0;
    }
    *(__int128 *)0x70000190 = 0;
    *(int *)0x70000190 = 0x70000000;
    *(__int128 *)0x700000c0 = 0;
    *(int *)0x700000c0 = 0x1000000c;
    g_1dc0370 += 4;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, (void *)0x700000c0);
    while (g_1000a000 & 0x100) ;
}
