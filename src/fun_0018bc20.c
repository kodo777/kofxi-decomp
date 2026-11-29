#include "symbols.h"
#include "camera.h"

/* cam_getEdgeSide 0x18BC20, 96 bytes */
/* desc: Returns -1 or -2 if the X position is within 32 of the left or right view edge, else 0. */
int cam_getEdgeSide(short *p)
{
    short v = *p;
    short hi = g_cam.viewLeft + 32;
    short lo = g_cam.viewRight - 32;
    if (v <= hi)
        return -1;
    if (v >= lo)
        return -2;
    return 0;
}
