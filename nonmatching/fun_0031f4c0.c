/* NON-MATCHING best attempt: best 57.3%: scheduler order differs (target preloads g_9bdb24/g_9bdb20 and 480/640 consts early, ours 4 bytes short); tried struct vs scalar globals, local array vs extern floats for 3d0998/09a0/09a8, local copy of scale */
#include "symbols.h"
#include "camera.h"

extern short g_9bdb20, g_9bdb22, g_9bdb28, g_9bdb2a, g_9bdb1a;
extern float g_9bdb24;
extern int g_3d09b0;
extern float g_3d0998, g_3d09a0, g_3d09a8;
extern void FUN_00303600(int);
extern void FUN_00303480(float *v);

/* cam_updateView 0x31F4C0, 336 bytes */
void FUN_0031f4c0(void)
{
    float v[3];
    float s = g_9bdb24;

    g_9bdb2c = g_9bdb22 + g_9bdb2a;
    g_cam.marginTop = g_9bdb2c;
    g_9bdb30 = g_9bdb20 + g_9bdb28;
    g_9bdb1c = g_9bdb30 + 32;
    g_9bdb2e = (float)g_9bdb2c + 480.0f * s;
    g_9bdb1a = g_9bdb2e - 32;
    g_9bdb32 = (float)g_9bdb30 + 640.0f * s;
    g_9bdb1e = g_9bdb32 - 32;
    v[2] = g_3d09a8;
    v[1] = g_3d09a0;
    v[0] = g_3d0998;
    FUN_00303600((int)(182.04445f * (float)g_3d09b0));
    FUN_00303480(v);
}
