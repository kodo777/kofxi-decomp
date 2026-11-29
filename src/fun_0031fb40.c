#include "symbols.h"
#include "camera.h"

/* cam_getScrollStepY 0x31FB40, 64 bytes */
/* desc: Returns the difference from the camera's Y scroll to a target, clamped to 16 either way. */
int cam_getScrollStepY(int a)
{
    int d = a - g_cam.scrollY.v;
    if (d > 16) {
        d = 16;
    } else if (d < -16) {
        d = -16;
    }
    return d;
}
