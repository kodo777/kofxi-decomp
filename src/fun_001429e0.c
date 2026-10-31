#include "symbols.h"

/* FUN_001429e0 0x1429E0, 144 bytes */
float FUN_001429e0(float x)
{
    if (x <= 90.0f) {
        return x;
    }
    if (x <= 180.0f) {
        return 180.0f - x;
    }
    if (x <= 270.0f) {
        return x - 180.0f;
    }
    if (x <= 320.0f) {
        return 360.0f - x;
    }
}
