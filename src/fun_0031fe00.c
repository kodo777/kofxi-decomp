#include "symbols.h"
#include "camera.h"

/* FUN_0031fe00 0x31FE00, 80 bytes */
void FUN_0031fe00(void)
{
    int v;
    if (g_cam.scrollX <= 0) {
        g_cam.scrollX = 0;
    }
    v = g_stage.w - 640;
    if (g_cam.scrollX >= v) {
        g_cam.scrollX = v;
    }
}
