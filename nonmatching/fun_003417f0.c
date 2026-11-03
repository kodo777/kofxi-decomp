/* NON-MATCHING best attempt: best 98.5%: only lui temp regs differ (v0/v1 swapped for g_1ddea58/g_1ddea90 and aa8/aac); tried direct globals, local ptr before/after store, #define, unsigned g_1ddea90 */
#include "symbols.h"

/* fun_003417f0 0x3417F0, 112 bytes */
void FUN_003417f0(int a)
{
    int *p;
    FUN_00341720();
    g_1ddea90 = a;
    p = g_1ddea58;
    g_1ddeaa0 = p[0];
    g_1ddeaa4 = p[1];
    g_1ddeaa8 = p[2];
    g_1ddeaac = p[3];
    FUN_003410b0();
}
