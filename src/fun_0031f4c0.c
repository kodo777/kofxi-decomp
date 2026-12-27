/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define cam_setViewAngle cam_setViewAngle_shared_h
#define cam_setEyePosition cam_setEyePosition_shared_h
#include "symbols.h"
#include "camera.h"
#undef cam_setViewAngle
#undef cam_setEyePosition

typedef struct {
    float x;
    float y;
    float z;
} Njspoint331f4c0;
void cam_setViewAngle(int ang);
void cam_setEyePosition(Njspoint331f4c0 *p);
extern float g_3d0998;
extern float g_3d09a0;
extern float g_3d09a8;
extern int g_3d09b0;

/* FUN_0031f4c0 0x31F4C0, 336 bytes */
/* desc: Camera view rectangle from the scroll position, offset (s28, s2a) and scale (640 x 480 scaled), the margins 32 inside it,
 * then the eye position and view angle from the stage camera constants. */
void FUN_0031f4c0(void)
{
    Njspoint331f4c0 p;

    g_cam.viewTop = g_cam.scrollY.v + g_cam.s2a;
    g_cam.viewBottom = g_cam.viewTop + 480.0f * g_cam.scale;
    g_cam.viewLeft = g_cam.scrollX + g_cam.s28;
    g_cam.viewRight = g_cam.viewLeft + 640.0f * g_cam.scale;
    g_camBounds.top = g_cam.viewTop;
    g_camBounds.bottom = g_cam.viewBottom - 32;
    g_camBounds.left = g_cam.viewLeft + 32;
    g_camBounds.right = g_cam.viewRight - 32;
    p.x = g_3d0998;
    p.y = g_3d09a0;
    p.z = g_3d09a8;
    cam_setViewAngle(g_3d09b0 * 182.04445f);
    cam_setEyePosition(&p);
}
