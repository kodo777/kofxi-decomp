#include "symbols.h"
#include "camera.h"

/* bullet_cmdSetCamPair28 0x147BA0, 48 bytes */
/* desc: Script command that stores twice its two arguments in the camera halfwords at +0x28 and +0x2A. */
int bullet_cmdSetCamPair28(short *p)
{
    g_cam.s28 = p[0] * 2;
    g_cam.s2a = p[1] * 2;
    return 2;
}
