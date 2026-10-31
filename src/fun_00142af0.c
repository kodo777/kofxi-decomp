#include "symbols.h"

/* math_wrapDegrees 0x142AF0, 192 bytes */
float math_wrapDegrees(float a)
{
    float r = a;
    if (!(a < 360.0f)) {
        r = a - (float)((int)(a / 360.0f) * 360);
    }
    if (a < 0.0f) {
        r = 360.0f + (a - (float)((int)(a / 360.0f) * 360));
    }
    return r;
}
