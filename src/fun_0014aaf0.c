#include "symbols.h"

#pragma push
#pragma opt_foldconstants off

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float mx;
    float d;
    float f;
    float z;
    mx = 999.0f;
    d = 255.0f;
    f = mx / d;
    f *= 250.0f;
    f -= (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return (int)(f - 999.0f);
}

#pragma pop
