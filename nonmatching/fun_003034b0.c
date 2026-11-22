/* NON-MATCHING best attempt: best 99.6%: plain double C (*a = 7.93951 + g_9e9790; ... *c = 1.0 + 0.15 * (float)(1653.922 + g_9e9798) / 182.0;) lets CW emit the soft-float calls and hoist constants exactly (was 85% with explicit dpadd calls); only the prologue order of the arg moves differs: target moves a2->s0 first, then a0->s2, a1->s1; ours a0->s2, a1->s1, a2->s0. Tried: float temp for the third sum, inlined, local pointer copies (pc declared first). Not tried: permuter, other param types for c, register keyword */
#include "symbols.h"

/* FUN_003034b0 0x3034B0, 336 bytes */
void FUN_003034b0(float *a, float *b, float *c)
{
    *a = 7.93951 + g_9e9790;
    *b = 139.915 + g_9e9794;
    *c =1.0 + 0.15 * (float)(1653.922 + g_9e9798) / 182.0;
}
