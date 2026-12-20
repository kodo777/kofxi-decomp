/* NON-MATCHING best attempt: best 95.7% (was 95.1%): table value loaded into float t first (t=(float)*p; f=f*s-t) moved mul result to target closer; all 6 declaration positions for t identical 95.66. Remaining: top constant lui order 999/250/255, div/mul FP register assignment (product still fv0 vs target ft0/f2), missing nop, 140 vs 136 bytes. */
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
    float t;
    int *p;
    m = 999.0f;
    d = 255.0f;
    s = 250.0f;
    f = m / d;
    p = &g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    t = (float)*p;
    f = f * s - t;
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return f - 999.0f;
}

#pragma pop
