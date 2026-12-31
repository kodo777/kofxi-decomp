#include "symbols.h"
#include "ee_hw.h"

typedef struct Pkt1dde510 {
    unsigned long long q[14]; /* 0x00 */
    int w[24];                /* 0x70 */
} Pkt1dde510;

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde5e0;

#define W(off) p->w[((off) - 0x70) / 4]

#pragma push
#pragma opt_propagation off
/* gfx_drawSpriteQuadLinearBright 0x32E360, 640 bytes */
/* desc: Draws the loaded sprite texture as one bilinear-filtered rectangle with 8 added to each colour component, so slightly
 * brighter. */
void gfx_drawSpriteQuadLinearBright(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    Pkt1dde510 *p = (Pkt1dde510 *)g_1dde510;
    int b10, b9, b8, b11, x;
    p->q[0] = 0x1000000000000005ULL;
    p->q[1] = 14;
    p->q[2] = 0;
    p->q[3] = 63;
    p->q[4] = 0x2007D00665423480ULL;
    p->q[5] = 6;
    p->q[6] = 96;
    p->q[7] = 20;
    p->q[8] = 5;
    p->q[9] = 8;
    p->q[10] = 1;
    p->q[11] = 70;
    p->q[12] = 0x60AB400000008001ULL;
    p->q[13] = 0x513513ULL;
    W(0x70) = a4;
    W(0x74) = a5;
    W(0x78) = 0;
    W(0x7C) = 0;
    W(0x80) = b8 = a8 + 8;
    W(0x84) = b9 = a9 + 8;
    W(0x88) = b10 = a10 + 8;
    W(0x8C) = b11 = a11;
    W(0x90) = a0 * 16 + 0x6C00;
    if (g_9cb280) {
        x = a1 * 16 + 0x7000;
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    } else {
        x = a1 * 16 + 0x7000;
    }
    W(0x94) = x;
    W(0x98) = -22477;
    W(0x9C) = 0;
    W(0xA0) = a6;
    W(0xA4) = a7;
    W(0xA8) = 0;
    W(0xAC) = 0;
    W(0xB0) = b8;
    W(0xB4) = b9;
    W(0xB8) = b10;
    W(0xBC) = b11;
    W(0xC0) = a2 * 16 + 0x6C00;
    if (g_9cb280) {
        x = a3 * 16 + 0x7000;
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    } else {
        x = a3 * 16 + 0x7000;
    }
    W(0xC4) = x;
    W(0xC8) = -22477;
    W(0xCC) = 0;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x1000000D;
    g_1dde5e0 = 0;
    *(int *)&g_1dde5e0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
}
#pragma pop
