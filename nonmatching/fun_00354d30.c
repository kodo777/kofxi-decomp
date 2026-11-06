/* NON-MATCHING best attempt: best 92.3%: struct-pass retry (6 checks): local s copy of g_challenge.step (g_challenge.step = s + 1, no volatile re-read) and a volatile-cast read of g_challenge.flags at the top of case 0 (f, then the three stores, then ee4 = f | 0x40 | 0x80000) give the target's lw-first order (77.1% -> 92.3%). Left: CW folds 0x40|0x80000 into lui+ori 0x80040 while the target keeps ori 0x40 then or with a lui 0x8 hoisted to the top; split f |= 0x40 / f | 0x80000 and pre-or'ed volatile read did not help */
#include "symbols.h"
#include "challenge.h"

/* FUN_00354d30 0x354D30, 240 bytes */
int FUN_00354d30(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        {
            unsigned int f = *(volatile unsigned int *)&g_challenge.flags;
            g_challenge.w18 = 3;
            g_challenge.b09 = 5;
            g_challenge.w24 = 0;
            g_challenge.flags = f | 0x40 | 0x80000;
        }
        g_challenge.step = s + 1;
    default:
        break;
    case 1:
        if (g_challenge.w0c & 1) {
            g_challenge.w0c &= ~1;
            g_challenge.w24 = g_challenge.w24 + 1;
            if ((int)g_challenge.w24 >= 5) {
                return 1;
            }
        }
        break;
    }
    if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
        return 2;
    }
    return 0;
}
