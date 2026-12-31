#include "symbols.h"
#include "ee_hw.h"

typedef struct {
    int u, v, u2, v2;
    int r, g, b, a;
    int x, y, z, w;
} Vtx;

typedef struct {
    unsigned long long reg[12];
    Vtx v[2];
} Spr;

extern Spr g_1dde510[2];
extern __int128 g_1dde500;
extern __int128 g_1dde690;

#define CONV(x) (g_9cb280 ? ((((x) - 0x8000) * 448) / 480 + 0x7fff + 1) & ~0xF : (x))

#pragma push
#pragma opt_propagation off
#pragma opt_pulloutconstants off
/* gfx_drawSpriteQuadBlend50 0x32EA10, 1056 bytes */
/* desc: Draws the loaded sprite texture unfiltered and then again bilinear-filtered on top at 64/128 (50%) of the alpha. */
void gfx_drawSpriteQuadBlend50(int p0, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11)
{
    int x0, x1, a2;
    int y0, y1;
    Spr *s = (Spr *)&g_1dde510;
    int r, g, b, a;

    s[0].reg[0] = 0x1000000000000004ULL;
    s[0].reg[1] = 14;
    s[0].reg[2] = 0;
    s[0].reg[3] = 63;
    s[0].reg[4] = 0x2007D00665423480ULL;
    s[0].reg[5] = 6;
    s[0].reg[6] = 0;
    s[0].reg[7] = 20;
    s[0].reg[8] = 5;
    s[0].reg[9] = 8;
    s[0].reg[10] = 0x60AB400000008001ULL;
    s[0].reg[11] = 0x513513ULL;
    s[0].v[0].u = p4;
    s[0].v[0].v = p5;
    s[0].v[0].u2 = 0;
    s[0].v[0].v2 = 0;
    s[0].v[0].r = r = p8;
    s[0].v[0].g = g = p9;
    s[0].v[0].b = b = p10;
    s[0].v[0].a = a = p11;
    s[0].v[0].x = x0 = p0 * 16 + 0x6c00;
    s[0].v[0].y = CONV(y0 = p1 * 16 + 0x7000);
    s[0].v[0].z = -22477;
    s[0].v[0].w = 0;
    s[0].v[1].u = p6;
    s[0].v[1].v = p7;
    s[0].v[1].u2 = 0;
    s[0].v[1].v2 = 0;
    s[0].v[1].r = r;
    s[0].v[1].g = g;
    s[0].v[1].b = b;
    s[0].v[1].a = a;
    s[0].v[1].x = x1 = p2 * 16 + 0x6c00;
    s[0].v[1].y = CONV(y1 = p3 * 16 + 0x7000);
    s[0].v[1].z = -22477;
    s[0].v[1].w = 0;

    s[1].reg[0] = 0x1000000000000004ULL;
    s[1].reg[1] = 14;
    s[1].reg[2] = 0;
    s[1].reg[3] = 63;
    s[1].reg[4] = 0x2007D00665423480ULL;
    s[1].reg[5] = 6;
    s[1].reg[6] = 96;
    s[1].reg[7] = 20;
    s[1].reg[8] = 5;
    s[1].reg[9] = 8;
    s[1].reg[10] = 0x60AB400000008001ULL;
    s[1].reg[11] = 0x513513ULL;
    s[1].v[0].u = p4;
    s[1].v[0].v = p5;
    s[1].v[0].u2 = 0;
    s[1].v[0].v2 = 0;
    s[1].v[0].r = r;
    s[1].v[0].g = g;
    s[1].v[0].b = b;
    s[1].v[0].a = a2 = p11 * 64 / 128;
    s[1].v[0].x = x0;
    s[1].v[0].y = CONV(y0);
    s[1].v[0].z = -22477;
    s[1].v[0].w = 0;
    s[1].v[1].u = p6;
    s[1].v[1].v = p7;
    s[1].v[1].u2 = 0;
    s[1].v[1].v2 = 0;
    s[1].v[1].r = r;
    s[1].v[1].g = g;
    s[1].v[1].b = b;
    s[1].v[1].a = a2;
    s[1].v[1].x = x1;
    s[1].v[1].y = CONV(y1);
    s[1].v[1].z = -22477;
    s[1].v[1].w = 0;

    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x10000018;
    g_1dde690 = 0;
    *(int *)&g_1dde690 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
}
#pragma pop
