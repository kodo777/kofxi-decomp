#include "symbols.h"
#include "camera.h"

/* cam_clampScrollX 0x31FE00, 80 bytes */
void cam_clampScrollX(void)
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
