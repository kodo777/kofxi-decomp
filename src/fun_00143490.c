#include "symbols.h"
#include "camera.h"


/* FUN_00143490 0x143490, 112 bytes */
int FUN_00143490(Actor *p, int flag, unsigned short n)
{
    if (p->i01c > 0) {
        if (flag != 0) {
            if (((short *)p)[1] <= g_stage.marginTop + n) {
                return 1;
            }
        } else {
            if (((short *)p)[1] <= g_cam.marginTop + n) {
                return 1;
            }
        }
    }
    return 0;
}
