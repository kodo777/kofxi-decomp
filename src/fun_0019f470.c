#include "symbols.h"

/* f32_roundAwayFromZero 0x19F470, 96 bytes */
float f32_roundAwayFromZero(float x)
{
    int i;
    if (x >= 0.0f) {
        i = (int)x;
        if ((float)i != x) {
            i += 1;
        }
    } else {
        i = (int)x;
        if ((float)i != x) {
            i -= 1;
        }
    }
    return (float)i;
}
