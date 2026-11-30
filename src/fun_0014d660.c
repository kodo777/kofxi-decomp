#include "symbols.h"
#include "camera.h"

/* snd_calcStagePan 0x14D660, 160 bytes */
/* desc: Converts a world X position to a pan value from -1 to 1 relative to the screen centre. */
float snd_calcStagePan(short *p)
{
    float r = (float)(g_cam.scrollX + 320 - *p) / (float)(unsigned)g_stage.w;
    if (r > 1.0f) r = 1.0f;
    if (r < -1.0f) r = -1.0f;
    return r;
}
