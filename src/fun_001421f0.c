#include "symbols.h"
#include "camera.h"

/* FUN_001421f0 0x1421f0, 128 bytes */
unsigned short FUN_001421f0(short *p)
{
    unsigned short r = 0;
    short y = p[1];
    short x;
    if (y < g_cam.cullTop) r |= 1;
    if (g_cam.cullBottom < y) r |= 2;
    x = p[0];
    if (x < g_cam.cullLeft) r |= 4;
    if (g_cam.cullRight < x) r |= 8;
    return r;
}
