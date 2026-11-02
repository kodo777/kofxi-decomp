#include "symbols.h"
#include "camera.h"

/* FUN_001421f0 0x1421f0, 128 bytes */
unsigned short FUN_001421f0(short *p)
{
    unsigned short r = 0;
    short y = p[1];
    short x;
    if (y < g_cam.viewTop) r |= 1;
    if (g_cam.viewBottom < y) r |= 2;
    x = p[0];
    if (x < g_cam.viewLeft) r |= 4;
    if (g_cam.viewRight < x) r |= 8;
    return r;
}
