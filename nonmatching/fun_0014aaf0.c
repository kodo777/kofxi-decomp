/* NON-MATCHING best attempt: best 84.5% (was 81.7%): declaration-initialized float s = 250.0f (constant materialized early instead of after pointer) moved 250 lui to top, matching 3 target luis in sequence better; still missing 8 bytes and FP/reg schedule. tried 2026-12-19: cast_int, sbits local, union bitcast, volatile s (70-82.7%, stack/extra); s=250 statement after pointer was 81.7. */
#include "symbols.h"

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float m;
    float s = 250.0f;
    float d;
    float z;
    float f;
    int *p;
    m = 999.0f;
    d = 255.0f;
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
