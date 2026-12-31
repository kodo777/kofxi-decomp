#include "symbols.h"



/* hud_drawStunGaugeBar 0x1900C0, 560 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Draws a side's stun gauge bar for its active member, blinking red and white once the gauge is nearly empty. */
void hud_drawStunGaugeBar(int i)
{
    PolyVtx v[8];
    int p = i * 0x248;
    float x0 = g_bc11_0[i].v[0].x;
    short s = *(short *)((char *)&g_sides[0].member[0].stunGauge + p
                         + *((unsigned char *)&g_sides[0].b28 + p) * 0x20);
    float x1 = g_bc11_0[i].v[2].x;
    float xm;
    float y0;
    float y1;
    float z;

    v[0].x = x0;
    v[6].x = x1;
    v[7].x = x1;
    xm = x1 - x0;
    xm = x0 + (xm * (s / 112.0f));
    v[1].x = x0;
    v[2].x = xm;
    v[3].x = xm;
    v[4].x = xm;
    v[5].x = xm;
    v[0].y = g_bc11_0[i].v[0].y;
    y1 = g_bc11_0[i].v[1].y;
    v[1].y = y1;
    if (g_9cb280 == 1) {
        v[1].y += 1.0f;
    }
    y0 = v[0].y;
    y1 = v[1].y;
    z = g_bc11_0[i].v[0].z;
    v[2].y = y0;
    v[3].y = y1;
    v[4].y = y0;
    v[5].y = y1;
    v[6].y = y0;
    v[7].y = y1;
    v[0].z = z;
    v[1].z = z;
    v[2].z = z;
    v[3].z = z;
    v[4].z = z;
    v[5].z = z;
    v[6].z = z;
    v[7].z = z;
    if (s >= 37) {
        g_bc11_0[i].flashing = 0;
    }
    if (s < 29) {
        g_bc11_0[i].flashing = 1;
    }
    if (g_bc11_0[i].flashing != 0) {
        if (++g_bc11_0[i].blinkTimer & 4) {
            v[0].col = 0xffff0000;
        } else {
            v[0].col = 0xffffffff;
        }
    } else {
        v[0].col = 0xffff0000;
    }
    v[1].col = v[0].col;
    v[2].col = v[0].col;
    v[3].col = v[0].col;
    v[4].col = 0;
    v[5].col = v[4].col;
    v[6].col = v[4].col;
    v[7].col = v[4].col;
    gfx_drawWorldPolygon(v, 8, 1);
}
#pragma pop
