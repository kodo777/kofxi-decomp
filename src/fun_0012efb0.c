#include "symbols.h"

/* math_fabsf 0x12EFB0, 32 bytes */
float math_fabsf(float x)
{
    if (x > 0.0f) {
        return x;
    }
    return -x;
}
