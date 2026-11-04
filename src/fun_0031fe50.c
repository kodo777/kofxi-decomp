#include "symbols.h"
#include "camera.h"

/* cam_clampScrollY 0x31FE50, 80 bytes */
void cam_clampScrollY(void)
{
    int m;
    if (g_cam.scrollY.v <= 0) {
        g_cam.scrollY.v = 0;
    }
    m = g_stage.h - 480;
    if (g_cam.scrollY.v >= m) {
        g_cam.scrollY.v = m;
    }
}
