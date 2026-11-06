#include "symbols.h"
#include "camera.h"

/* FUN_00147ba0 0x147BA0, 48 bytes */
int FUN_00147ba0(short *p)
{
    g_cam.s28 = p[0] * 2;
    g_cam.s2a = p[1] * 2;
    return 2;
}
