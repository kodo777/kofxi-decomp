/* NON-MATCHING best attempt: best 57.3%: scheduler order differs (target preloads g_cam.scale/(*(short *)&g_cam.scrollX) and 480/640 consts early, ours 4 bytes short); tried struct vs scalar globals, local array vs extern floats for 3d0998/09a0/09a8, local copy of scale */
#include "symbols.h"
#include "camera.h"

extern int g_3d09b0;
extern float g_3d0998, g_3d09a0, g_3d09a8;
extern void FUN_00303600(int);
extern void FUN_00303480(float *v);

/* cam_updateView 0x31F4C0, 336 bytes */
void FUN_0031f4c0(void)
{
    float v[3];
    float s = g_cam.scale;

    g_cam.viewTop = (*(short *)&g_cam.scrollY) + g_cam.s2a;
    g_cam.marginTop = g_cam.viewTop;
    g_cam.viewLeft = (*(short *)&g_cam.scrollX) + g_cam.s28;
    g_cam.marginLeft = g_cam.viewLeft + 32;
    g_cam.viewBottom = (float)g_cam.viewTop + 480.0f * s;
    g_cam.marginBottom = g_cam.viewBottom - 32;
    g_cam.viewRight = (float)g_cam.viewLeft + 640.0f * s;
    g_cam.marginRight = g_cam.viewRight - 32;
    v[2] = g_3d09a8;
    v[1] = g_3d09a0;
    v[0] = g_3d0998;
    FUN_00303600((int)(182.04445f * (float)g_3d09b0));
    FUN_00303480(v);
}
