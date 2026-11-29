/* NON-MATCHING best attempt: best 82.7%: assigning s = g_cam.scale AFTER the viewTop statement (not as an initializer) went 57.9 -> 82.5%; v[0],v[1],v[2] assignment order (not reversed) 82.7%. Remaining: target loads scale between lh scrollY and lh s2a (before the viewTop store), ours loads it after the store; madd operand order differs (target 480*scale with 480 in ft5). A short y = scrollY local then s = scale then viewTop = y + s2a was worse. Untried: s*480.0f operand order, opt_propagation off / opt_common_subs off pragmas, the permuter */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define cam_setEyePosition FUN_00303480_shared_h
#define cam_setViewAngle FUN_00303600_shared_h
#include "symbols.h"
#undef cam_setEyePosition
#undef cam_setViewAngle
#include "camera.h"

extern int g_3d09b0;
extern float g_3d0998, g_3d09a0, g_3d09a8;
extern void cam_setViewAngle(int);
extern void cam_setEyePosition(float *v);

/* cam_updateView 0x31F4C0, 336 bytes */
void FUN_0031f4c0(void)
{
    float v[3];
    float s;

    g_cam.viewTop = g_cam.scrollY.v + g_cam.s2a;
    s = g_cam.scale;
    g_cam.marginTop = g_cam.viewTop;
    g_cam.viewLeft = g_cam.scrollX + g_cam.s28;
    g_cam.marginLeft = g_cam.viewLeft + 32;
    g_cam.viewBottom = (float)g_cam.viewTop + 480.0f * s;
    g_cam.marginBottom = g_cam.viewBottom - 32;
    g_cam.viewRight = (float)g_cam.viewLeft + 640.0f * s;
    g_cam.marginRight = g_cam.viewRight - 32;
    v[0] = g_3d0998;
    v[1] = g_3d09a0;
    v[2] = g_3d09a8;
    cam_setViewAngle((int)(182.04445f * (float)g_3d09b0));
    cam_setEyePosition(v);
}
