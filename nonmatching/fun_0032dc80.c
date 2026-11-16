/* NON-MATCHING best attempt: best 75.8%: register allocation differs (loop counter/sums in different regs, target 600 bytes vs ours 580; clamp branch layout). Tried unsigned vs int temps, hoisting tint components, ternary clamp (628 bytes), >=256 compare (bigger frame) */
/* symbols.h declares these with other types; this attempt keeps its own */
#define FUN_001014c8 FUN_001014c8_symbols_h
#include "symbols.h"
#undef FUN_001014c8
void FUN_001014c8(void *p, short a, int b, int c);   /* the call passes 4 arguments; never compiled before (repaired 2026-11-16) */

extern void FUN_001017f0(void *, void *);
extern void FUN_00101150(int, int);

/* FUN_0032dc80 0x32DC80, 608 bytes */
void FUN_0032dc80(unsigned short *pal, unsigned int tint)
{
    int sr, sg, sb;
    int i;
    int tg, tr, tb;
    int r, g, b;
    unsigned int c;
    unsigned short *src;
    unsigned int *dst;

    if (g_1da4780 != (int)pal || tint != g_1dcf398) {
        tr = (tint & 0xff0000) >> 16;
        tg = (tint & 0xff00) >> 8;
        tb = tint & 0xff;
        g_1dde4c0[0] = 0;
        sr = 0;
        sg = 0;
        sb = 0;
        src = pal + 1;
        dst = &g_1dde4c0[1];
        for (i = 1; i < 16; i++) {
            c = *src;
            r = ((c >> 10 & 0x1f) * 255) / 31 + tr;
            g = ((c >> 5 & 0x1f) * 255) / 31 + tg;
            b = ((c & 0x1f) * 255) / 31 + tb;
            if (r > 255) r = 255;
            if (g > 255) g = 255;
            if (b > 255) b = 255;
            sr += r;
            sg += g;
            sb += b;
            *dst = r | (b << 16) | 0x80000000 | (g << 8);
            src++;
            dst++;
        }
        g_1dde4c0[0] = (sr / 15) | ((sb / 15) << 16) | ((sg / 15) << 8);
        FUN_001014c8(g_1dde700, 16000, 1, 0);
        FUN_0010cee0(0);
        FUN_001017f0(g_1dde700, g_1dde4c0);
        FUN_00101150(0, 0);
        g_1da4780 = (int)pal;
        g_1dcf398 = tint;
    }
}
