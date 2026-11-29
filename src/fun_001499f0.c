#include "symbols.h"
#include "camera.h"


/* desc: Script command that, when the Y velocity is positive, places the object's Y at an offset from the stage or camera top
 * margin and zeroes +0x4C. */
int bullet_cmdSetYFromTopIfRising(unsigned short *a0, char *a1) {
    int k = a0[0];
    unsigned short v = a0[1];
    if (*(int *)(a1 + 28) > 0) {
        if (k != 0) {
            *(short *)(a1 + 2) = g_stage.marginTop + v;
        } else {
            *(short *)(a1 + 2) = g_cam.marginTop + v;
        }
    }
    *(int *)(a1 + 76) = 0;
    return 2;
}
