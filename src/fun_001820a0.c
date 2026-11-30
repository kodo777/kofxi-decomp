#include "symbols.h"
#include "camera.h"


/* actor_branchCondLinkNearCamTop 0x1820A0, 112 bytes */
/* desc: Succeeds when the rising linked actor is within 0x128 of the camera top margin or does not exist. */
int actor_branchCondLinkNearCamTop(char *a)
{
    short *p;
    unsigned char ok;
    *(int *)(a + 0x530) |= 0x20000;
    p = *(short **)(a + 0x51c);
    ok = 0;
    if (p == 0) {
        return 1;
    }
    if (*(int *)(p + 14) > 0) {
        ok = 1;
    }
    if (ok) {
        if (p[1] <= g_cam.marginTop + 0x128) {
            return 1;
        }
    }
    return 0;
}
