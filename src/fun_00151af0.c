#include "symbols.h"
#include "camera.h"

/* FUN_00151af0 0x151AF0, 448 bytes */
short FUN_00151af0(int idx, int sel)
{
    float a = g_cam.scrollRangeX;
    float b = g_cam.scrollRangeY;
    short x = (short)((((float)g_cam.scrollX - a) / a) * ((float)g_92f108 - (float)g_92f108 * g_92f130[idx][0]));
    short y = (short)((((float)g_cam.scrollY.v - b) / b) * ((float)g_92f10a - (float)g_92f10a * g_92f134[idx][0]));
    if (sel) return y;
    return x;
}
