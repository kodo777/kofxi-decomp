#include "symbols.h"

typedef struct GV {
    float x, y, z;
    unsigned int c;
} GV;

typedef struct GF { float f; char pad[0x34]; } GF;
typedef struct GS { short h; char pad[0x36]; } GS;
typedef struct GB { unsigned char b; char pad[0x37]; } GB;

extern GF g_bc11_0[], g_bc11_1[], g_bc11_2[], g_bc11_4[], g_bc11_6[];
extern GS g_9bc912[];
extern GB g_9bc914[];
extern void gfx_drawWorldPolygon(GV *v, int n, int m);

/* hud_drawStunGaugeBar 0x1900C0, 560 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Draws a side's stun gauge bar for its active member, blinking red and white once the gauge is nearly empty. */
void hud_drawStunGaugeBar(int i)
{
    GV v[8];
    int p = i * 0x248;
    float x0 = g_bc11_0[i].f;
    short s = *(short *)((char *)&g_sides[0].member[0].stunGauge + p
                         + *((unsigned char *)&g_sides[0].b28 + p) * 0x20);
    float x1 = g_bc11_6[i].f;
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
    v[0].y = g_bc11_1[i].f;
    y1 = g_bc11_4[i].f;
    v[1].y = y1;
    if (g_9cb280 == 1) {
        v[1].y += 1.0f;
    }
    y0 = v[0].y;
    y1 = v[1].y;
    z = g_bc11_2[i].f;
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
        g_9bc914[i].b = 0;
    }
    if (s < 29) {
        g_9bc914[i].b = 1;
    }
    if (g_9bc914[i].b != 0) {
        if (++g_9bc912[i].h & 4) {
            v[0].c = 0xffff0000;
        } else {
            v[0].c = 0xffffffff;
        }
    } else {
        v[0].c = 0xffff0000;
    }
    v[1].c = v[0].c;
    v[2].c = v[0].c;
    v[3].c = v[0].c;
    v[4].c = 0;
    v[5].c = v[4].c;
    v[6].c = v[4].c;
    v[7].c = v[4].c;
    gfx_drawWorldPolygon(v, 8, 1);
}
#pragma pop
