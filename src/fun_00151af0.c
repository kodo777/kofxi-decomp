#include "symbols.h"
#include "camera.h"

/* stage_getParallaxScroll 0x151AF0, 448 bytes */
/* desc: Returns the X or Y scroll offset of a parallax layer for the current camera position. */
short stage_getParallaxScroll(int idx, int sel)
{
    float a = g_cam.homeX;
    float b = g_cam.homeY;
    short x = (short)((((float)g_cam.scrollX - a) / a) * ((float)g_stage.rangeX - (float)g_stage.rangeX * g_92f130[idx][0]));
    short y = (short)((((float)g_cam.scrollY.v - b) / b) * ((float)g_stage.rangeY - (float)g_stage.rangeY * g_92f134[idx][0]));
    if (sel) return y;
    return x;
}
