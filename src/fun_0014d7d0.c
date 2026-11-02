#include "symbols.h"

extern float math_fabsf(float x);

/* fun_0014d7d0 0x14D7D0, 96 bytes */
float FUN_0014d7d0(float x)
{
    float r = 1.0f - math_fabsf(x);
    if (r < 0.0f) {
        r = 0.0f;
    }
    if (!(r <= 1.0f)) {
        r = 1.0f;
    }
    return r;
}
