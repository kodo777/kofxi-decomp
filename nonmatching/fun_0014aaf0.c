/* NON-MATCHING best attempt: best 95.1% (was 84.5%): statement order m=999; d=255; s=250; f=m/d; p=...; f=f*s-*p with uninitialized declarations, order z,f,m,d,s (also 95.1 with m,d,z,f,s) improved constant/schedule; declaration permutations m/f/s/d/z variants 94.5-95.1%. Remaining: target 999/250/255 lui order and FP reg assignment/extra nop, size 140 vs 136. */
#include "symbols.h"

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float z;
    float f;
    float m;
    float d;
    float s;
    int *p;
    m = 999.0f;
    d = 255.0f;
    s = 250.0f;
    f = m / d;
    p = &g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    f = f * s - *p;
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return f - 999.0f;
}

#pragma pop
