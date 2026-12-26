#include "symbols.h"

/* a gauge's screen frame (64 bytes) */
typedef struct {
    float x0, y0, z;
    float unk0c;
    float y1;
    float unk14;
    float x2;
    float unk1c[8];
    unsigned short alpha;
    char pad3e[2];
} Gauge18fcc0;

/* a vertex of the gauge polygon */
typedef struct {
    float x;
    float y;
    float z;
    unsigned int col;
} Vtx18fcc0;

extern Gauge18fcc0 g_bc7_0[4][2];
extern unsigned int D_364D00[];
extern void FUN_00304b30(Vtx18fcc0 *v, int n, int a);

/* FUN_0018fcc0 0x18FCC0, 496 bytes */
/* desc: Draws side's power gauge: 8 vertices, the filled part (level n + 1 colour) up to the fraction of the current 112-unit
 * stock, the rest in level n's colour. */
void FUN_0018fcc0(int side)
{
    Vtx18fcc0 pv[8];
    int i;
    float frac;
    float w;
    int n;

    w = g_bc7_0[side][0].x2 - g_bc7_0[side][0].x0;
    n = g_sides[side].i38 / 112;
    frac = (float)(g_sides[side].i38 % 112) / 112.0f;
    pv[0].x = g_bc7_0[side][0].x0;
    pv[1].x = pv[0].x;
    pv[2].x = pv[0].x + w * frac;
    pv[3].x = pv[2].x;
    pv[4].x = pv[2].x;
    pv[5].x = pv[2].x;
    pv[6].x = g_bc7_0[side][0].x2;
    pv[7].x = pv[6].x;
    pv[0].y = g_bc7_0[side][0].y0;
    pv[1].y = g_bc7_0[side][0].y1;
    if (g_9cb280 == 1) {
        pv[1].y += 1.0f;
    }
    for (i = 1; i <= 3; i++) {
        pv[i * 2].y = pv[0].y;
        (pv + 1)[i * 2].y = pv[1].y;
    }
    for (i = 0; i < 8; i++) {
        pv[i].z = g_bc7_0[side][0].z;
    }
    pv[0].col = (D_364D00 + 1)[n];
    pv[0].col |= g_bc7_0[side][0].alpha << 24;
    pv[1].col = pv[0].col;
    pv[2].col = pv[0].col;
    pv[3].col = pv[0].col;
    pv[4].col = D_364D00[n];
    if (n) {
        pv[4].col |= g_bc7_0[side][0].alpha << 24;
    }
    pv[5].col = pv[4].col;
    pv[6].col = pv[5].col;
    pv[7].col = pv[6].col;
    FUN_00304b30(pv, 8, 1);
}
