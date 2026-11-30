#include "symbols.h"

extern int g_35e7c8;
void FUN_0019f2b0(int a, int b);
void FUN_0019f3a0(float *v, int n, int m, int c);

/* stage_drawScreenOverlay 0x153470, 176 bytes */
/* desc: Draws a 640x480 quad of a single colour over the screen with its own blend settings. */
void stage_drawScreenOverlay(void)
{
    float v[16];
    FUN_0019f2b0(0, 5);
    FUN_0019f2b0(1, 11);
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
    FUN_0019f3a0(v, 4, 1, g_35e7c8);
    FUN_0019f2b0(0, 8);
    FUN_0019f2b0(1, 6);
}
