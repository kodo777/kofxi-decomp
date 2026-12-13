/* NON-MATCHING best attempt: best 82.7%: parked tier 2026-12-14 (rule E): the remaining difference breaks the tie/height part of the rule: target picks the scale lwc1 (greater height, feeds madd->trunc->sh chain) between lh scrollY and lh s2a, ours keeps statement order (s2a, addu, then scale). Tried: opt_propagation off = no change (82.7); opt_common_subs off = 27.3; moving marginTop = viewTop after the viewLeft statement puts the scale load in exactly the target slot (scrollY, scale, s2a) but delays the viewTop/marginTop stores past lh scrollX and drops 4 bytes (62.2), so the scale-load slot is tied to the marginTop store position. Untried: marginTop/viewTop as a short local reused by both stores with the viewLeft-first order, the permuter */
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
