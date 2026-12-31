/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_92f348 g_92f348_shared_h
#define g_cam g_cam_shared_h   /* (CameraState: volatile members) */
#define FUN_0031b310 FUN_0031b310_shared_h
#define s_35e7c0 s_35e7c0_shared_h
#include "symbols.h"
#undef g_92f348
#undef g_cam
#undef FUN_0031b310
#undef s_35e7c0

typedef struct {
    float x;
    float y;
    float z;
    float u;
    float v;
    unsigned int col;
    unsigned int ocol;
} Vtx153930;
typedef struct {
    int unk[4];
    void *work;
} Task153930;
/* the camera (include/camera.h CameraState, 0x9BDB20) without its volatile members: with them CW schedules every g_cam
   access of this function conservatively (1412 bytes instead of 1420) */
typedef struct {
    short scrollX;
    short scrollY;
    float scale;
    short s28;
    short s2a;
    short viewTop;
    short viewBottom;
    short viewLeft;
    short viewRight;
} CamView153930;
extern CamView153930 g_cam;
typedef struct {
    void *filename;
    unsigned int attr;
    unsigned int texaddr;
} Njstexname153930;
typedef struct {
    Njstexname153930 *textures;
    unsigned int nbTexture;
} Njstexlist153930;
extern unsigned short g_92f348;
void stage_LensFlareTask(Task153930 *t);
void gfx_setDrawFlagsStub(int mode);
void gfx_bindTextureStub(Njstexlist153930 *tl);
void FUN_0031b310(void *v, int b, int tex, int n);
typedef struct {
    short x;
    short a;
} Flarekey153930;
extern Njstexlist153930 s_35e7c0;
extern float g_35e7d0[7];
extern float g_35e7f0[7];
extern int g_35e810[6];
extern Flarekey153930 g_35e830[10];
extern int g_92ef60;

/* stage_LensFlareTask 0x153930, 1424 bytes */
/* desc: Task created as LensFlare on stage 4 that draws seven flare quads along a line that follows the camera, with alpha
 * interpolated from the scroll position. */
void stage_LensFlareTask(Task153930 *t)
{
    int i;
    int x0;
    int y0;
    int px;
    int py;
    int dx;
    int dy;
    int cx;
    int cy;
    Vtx153930 v[4];
    Vtx153930 *vp;
    int tex[7] = { 0, 0, 0, 3, 0, 1, 2 };
    float uv[4][4] = {
        { 0.0f, 0.0f, 64.0f, 64.0f },
        { 0.0f, 136.0f, 128.0f, 128.0f },
        { 136.0f, 0.0f, 128.0f, 128.0f },
        { 0.0f, 0.0f, 64.0f, 64.0f },
    };
    float u0;
    float v0;
    float u1;
    float v1;
    short sx[4];
    short sy[4];
    short w;
    short h;
    float z;
    float f;
    unsigned char a;
    unsigned int col;

    z = 11.8000002f;
    if (g_92f348 & 2) {
        return;
    }
    x0 = g_35e810[4];
    y0 = g_35e810[5];
    px = (float)(g_35e810[2] - g_35e810[0]) * (g_cam.viewLeft / 896.0f) + (g_cam.viewLeft + g_35e810[0]);
    py = (float)(g_35e810[3] - g_35e810[1]) * (g_cam.viewLeft / 896.0f) + (g_cam.viewTop + g_35e810[1]);
    for (i = 1; i < 10; i++) {
        if (g_cam.scrollX <= g_35e830[i].x) {
            f = (float)(g_cam.scrollX - g_35e830[i - 1].x) /
                (float)(g_35e830[i].x - g_35e830[i - 1].x);
            if (g_35e830[i].a < 0) {
                a = ((g_35e830 + 1)[i].a - g_35e830[i - 1].a) * f + g_35e830[i - 1].a;
            } else {
                a = g_35e830[i].a;
            }
            break;
        }
    }
    dx = px - x0;
    dy = py - y0;
    col = (a << 24) | 0xFFFFFF;
    gfx_bindTextureStub(&s_35e7c0);
    gfx_setDrawFlagsStub(8192);
    u0 = 0.0f;
    u1 = 1.0f;
    v0 = 0.0f;
    v1 = 1.0f;
    for (i = 0; i < 7; i++) {
        cx = x0 + g_35e7d0[i] * dx;
        cy = y0 + g_35e7d0[i] * dy;
        z += 0.01f;
        w = g_35e7f0[i] * uv[tex[i]][2];
        h = g_35e7f0[i] * uv[tex[i]][3];
        sx[0] = cx - w / 2;
        sx[1] = sx[0];
        sx[2] = cx + w / 2;
        sx[3] = sx[2];
        sy[0] = cy - h / 2;
        sy[1] = cy + h / 2;
        sy[2] = sy[0];
        sy[3] = sy[1];
        vp = v;
        vp->x = sx[0];
        vp->y = sy[0];
        vp->z = z;
        vp->u = u0;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[1];
        vp->y = sy[1];
        vp->z = z;
        vp->u = u0;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[2];
        vp->y = sy[2];
        vp->z = z;
        vp->u = u1;
        vp->v = v0;
        vp->col = col;
        vp->ocol = 0;
        vp++;
        vp->x = sx[3];
        vp->y = sy[3];
        vp->z = z;
        vp->u = u1;
        vp->v = v1;
        vp->col = col;
        vp->ocol = 0;
        v[0].x -= g_cam.viewLeft + 320;
        v[0].y -= g_cam.viewTop + 240;
        v[1].x -= g_cam.viewLeft + 320;
        v[1].y -= g_cam.viewTop + 240;
        v[2].x -= g_cam.viewLeft + 320;
        v[2].y -= g_cam.viewTop + 240;
        v[3].x -= g_cam.viewLeft + 320;
        v[3].y -= g_cam.viewTop + 240;
        FUN_0031b310(v, 0, g_92ef60, tex[i]);
    }
}
