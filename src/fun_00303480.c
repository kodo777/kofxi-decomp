#include "symbols.h"

/* cam_setEyePosition 0x303480, 48 bytes */
/* desc: Stores the three-float view vector passed by the camera view update. */
void cam_setEyePosition(float *v)
{
    g_9e9790 = v[0];
    g_9e9794 = v[1];
    g_9e9798 = v[2];
}
