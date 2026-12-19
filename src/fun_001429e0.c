#include "symbols.h"
#include "port.h"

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
    /* port: x > 320 returns f0 unchanged; both calls (bullet_updateHoming 0x142F70, 0x143164) come right after
     * mov.s f25,f0 / mov.s f12,f25 with f0 = math_wrapDegrees(...) = x, so the PS2 returns x */
    PORT_RETURN(x)
}
