#include "symbols.h"

/* math_referenceAngleDeg 0x1429E0, 144 bytes */
/* desc: Folds an angle in degrees into its first-quadrant reference angle. */
float math_referenceAngleDeg(float x)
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
