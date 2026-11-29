#include "symbols.h"
#include "camera.h"

/* FUN_00143280 0x143280, 112 bytes */
int FUN_00143280(Actor *p, int a, unsigned short b)
{
    if (p->i01c < 0) {
        if (a != 0) {
            if (!(((short *)p)[1] < g_stage.marginBottom - b)) {
                return 1;
            }
        } else {
            if (!(((short *)p)[1] < g_cam.marginBottom - b)) {
                return 1;
            }
        }
    }
    return 0;
}
