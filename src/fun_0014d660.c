#include "symbols.h"
#include "camera.h"

/* FUN_0014d660 0x14D660, 160 bytes */
float FUN_0014d660(short *p)
{
    float r = (float)(g_cam.scrollX + 320 - *p) / (float)(unsigned)g_stage.w;
    if (r > 1.0f) r = 1.0f;
    if (r < -1.0f) r = -1.0f;
    return r;
}
