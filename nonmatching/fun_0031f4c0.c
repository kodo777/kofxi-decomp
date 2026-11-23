/* NON-MATCHING best attempt: best 57.9%: target loads scrollY before scale (lh 0x22, lwc1 0x24, lh 0x2a) and hoists the 480/640 mtc1 before the scrollX load; ours loads scale first. Output is identical with: scale local declared before or after a scrollY local, volatile vs cast-away scrollX/scrollY. Using g_cam.scale directly (no local) with v[] assigned first: 45.3%, scale loaded twice. Untried: a struct for the 0x3d0998..0x3d09b0 stride-8 globals, the permuter */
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

    g_cam.viewTop = g_cam.scrollY.v + g_cam.s2a;
    g_cam.marginTop = g_cam.viewTop;
    g_cam.viewLeft = g_cam.scrollX + g_cam.s28;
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
