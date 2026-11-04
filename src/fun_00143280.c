#include "symbols.h"
#include "camera.h"

/* FUN_00143280 0x143280, 112 bytes */
int FUN_00143280(short *p, int a, unsigned short b)
{
    if (*(int *)((char *)p + 0x1c) < 0) {
        if (a != 0) {
            if (!(p[1] < g_stage.marginBottom - b)) {
                return 1;
            }
        } else {
            if (!(p[1] < g_cam.marginBottom - b)) {
                return 1;
            }
        }
    }
    return 0;
}
