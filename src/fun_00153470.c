#include "symbols.h"

extern int g_35e7c8;
void gfx_setRenderStateStub(int a, int b);
void gfx_drawScreenVertsStub(float *v, int n, int m, int c);

/* stage_drawScreenOverlay 0x153470, 176 bytes */
/* desc: Draws a 640x480 quad of a single colour over the screen with its own blend settings. */
void stage_drawScreenOverlay(void)
{
    float v[16];
    gfx_setRenderStateStub(0, 5);
    gfx_setRenderStateStub(1, 11);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 2.6499998f;
    *(int *)&v[3] = g_35e7c8;
    v[4] = 0.0f;
    v[5] = 480.0f;
    v[6] = 2.6499998f;
    *(int *)&v[7] = g_35e7c8;
    v[8] = 640.0f;
    v[9] = 0.0f;
    v[10] = 2.6499998f;
    *(int *)&v[11] = g_35e7c8;
    v[12] = 640.0f;
    v[13] = 480.0f;
    v[14] = 2.6499998f;
    *(int *)&v[15] = g_35e7c8;
    gfx_drawScreenVertsStub(v, 4, 1, g_35e7c8);
    gfx_setRenderStateStub(0, 8);
    gfx_setRenderStateStub(1, 6);
}
