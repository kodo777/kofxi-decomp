/* FUN_0014aa00 0x14AA00, 240 bytes
 * opt_foldconstants off alone keeps k = mx / d and the final 999.0f
 * separate, giving the target FP register allocation (product ft0,
 * result fv1, zero fv0) byte-identically.
 */
#include "symbols.h"

/* FUN_0014aa00 0x14AA00, 240 bytes */
#pragma push
#pragma opt_foldconstants off
int FUN_0014aa00(unsigned int arg0)
{
    unsigned int id = arg0 & 0xFFFF;
    unsigned short v;
    float mx;
    float d;
    float k;
    float f;
    float z;
    if (id == 0x10F || id == 0x110 || (id - 0x112) < 2) {
        v = 0xDC;
    } else {
        v = 0xE6;
    }
    mx = 999.0f;
    d = 255.0f;
    k = mx / d;
    f = k * (float)v;
    f -= (float)g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    z = 0.0f;
    if (f < z) {
        f = z;
    }
    return (int)(f - 999.0f);
}
#pragma pop
