#include "symbols.h"
#include "camera.h"

extern void FUN_0031b310(void *p, int a, int b, int c);

/* stage_drawPanelQuad 0x151CB0, 1072 bytes */
/* desc: Positions a panel quad using parallax scroll, flip flags and scale, then submits it for drawing. */
void stage_drawPanelQuad(short *a, char *b, unsigned char c, int d, float f1, float f2)
{
    float x, y, w, h, x2, y2;
    float hx = g_cam.homeX;
    float hy = g_cam.homeY;
    short ox = (short)((((float)g_cam.scrollX - hx) / hx) * ((float)g_stage.rangeX - (float)g_stage.rangeX * g_92f130[c][0]));
    short oy;
    x = g_92efd8 + (a[0] + (*(short *)(b + 0x86) + ox));
    oy = (short)((((float)g_cam.scrollY.v - hy) / hy) * ((float)g_stage.rangeY - (float)g_stage.rangeY * g_92f134[c][0]));
    y = g_92efda + (a[1] + (*(short *)(b + 0x88) + oy));
    w = *(unsigned short *)(b + 0x82) * f1;
    h = *(unsigned short *)(b + 0x84) * f2;
    if (*(unsigned char *)(b + 0x8a) & 2) {
        x2 = x - w;
        *(float *)(b + 8) = x;
        *(float *)(b + 0x24) = x;
        *(float *)(b + 0x40) = x2;
        *(float *)(b + 0x5c) = x2;
    } else {
        x2 = x + w;
        *(float *)(b + 8) = x;
        *(float *)(b + 0x24) = x;
        *(float *)(b + 0x40) = x2;
        *(float *)(b + 0x5c) = x2;
    }
    if (*(unsigned char *)(b + 0x8a) & 1) {
        y2 = y - h;
        *(float *)(b + 0xc) = y;
        *(float *)(b + 0x28) = y2;
        *(float *)(b + 0x44) = y;
        *(float *)(b + 0x60) = y2;
    } else {
        y2 = y + h;
        *(float *)(b + 0xc) = y;
        *(float *)(b + 0x28) = y2;
        *(float *)(b + 0x44) = y;
        *(float *)(b + 0x60) = y2;
    }
    *(float *)(b + 0x10) = *(float *)(a + 2);
    *(float *)(b + 0x2c) = *(float *)(a + 2);
    *(float *)(b + 0x48) = *(float *)(a + 2);
    *(float *)(b + 0x64) = *(float *)(a + 2);
    *(float *)(b + 8) -= (float)(g_cam.viewLeft + 0x140);
    *(float *)(b + 0xc) -= (float)(g_cam.viewTop + 0xf0);
    *(float *)(b + 0x24) -= (float)(g_cam.viewLeft + 0x140);
    *(float *)(b + 0x28) -= (float)(g_cam.viewTop + 0xf0);
    *(float *)(b + 0x40) -= (float)(g_cam.viewLeft + 0x140);
    *(float *)(b + 0x44) -= (float)(g_cam.viewTop + 0xf0);
    *(float *)(b + 0x5c) -= (float)(g_cam.viewLeft + 0x140);
    *(float *)(b + 0x60) -= (float)(g_cam.viewTop + 0xf0);
    FUN_0031b310(b + 8, *(unsigned char *)(b + 0x8b), g_92ef68, *(short *)(b + 0x80) + 1);
}
