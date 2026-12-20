#include "symbols.h"

/* FUN_0014ab80 0x14AB80, 192 bytes
 * opt_foldconstants off keeps the final 999.0f literal separate from the
 * initial mx = 999.0f (no CSE), so 'f - 999.0f' emits the target's reload
 * of +999.0f and sub.s.
 */
#pragma push
#pragma opt_foldconstants off
int FUN_0014ab80(unsigned int a)
{
    float mx = 999.0f;
    float d = 255.0f;
    float k = mx / d;
    float f = k * (float)a;
    f = f - (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f - 999.0f);
}
#pragma pop
