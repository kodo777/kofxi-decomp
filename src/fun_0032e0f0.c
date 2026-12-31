#include "symbols.h"
#include "ee_hw.h"

typedef struct Pkt1dde510 {
    unsigned long long q[12]; /* 0x00 */
    int w[24];                /* 0x60 */
} Pkt1dde510;

extern char g_1dde510[];
extern __int128 g_1dde500;
extern __int128 g_1dde5d0;

#define W(off) p->w[((off) - 0x60) / 4]

#pragma push
#pragma opt_propagation off
/* gfx_drawSpriteQuadLinear 0x32E0F0, 624 bytes */
/* desc: Draws the loaded sprite texture as one rectangle with bilinear filtering (TEX1 = 96) and waits for the DMA to finish. */
void gfx_drawSpriteQuadLinear(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
                  int a8, int a9, int a10, int a11)
{
    Pkt1dde510 *p = (Pkt1dde510 *)g_1dde510;
    int b8, b9, b10, b11, x;
    p->q[0] = 0x1000000000000004ULL;
    p->q[1] = 14;
    p->q[2] = 0;
    p->q[3] = 63;
    p->q[4] = 0x2007D00665423480ULL;
    p->q[5] = 6;
    p->q[6] = 96;
    p->q[7] = 20;
    p->q[8] = 5;
    p->q[9] = 8;
    p->q[10] = 0x60AB400000008001ULL;
    p->q[11] = 0x513513ULL;
    W(0x60) = a4;
    W(0x64) = a5;
    W(0x68) = 0;
    W(0x6C) = 0;
    W(0x70) = b8 = a8;
    W(0x74) = b9 = a9;
    W(0x78) = b10 = a10;
    W(0x7C) = b11 = a11;
    W(0x80) = a0 * 16 + 0x6C00;
    if (g_9cb280) {
        x = a1 * 16 + 0x7000;
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    } else {
        x = a1 * 16 + 0x7000;
    }
    W(0x84) = x;
    W(0x88) = -22477;
    W(0x8C) = 0;
    W(0x90) = a6;
    W(0x94) = a7;
    W(0x98) = 0;
    W(0x9C) = 0;
    W(0xA0) = b8;
    W(0xA4) = b9;
    W(0xA8) = b10;
    W(0xAC) = b11;
    W(0xB0) = a2 * 16 + 0x6C00;
    if (g_9cb280) {
        x = a3 * 16 + 0x7000;
        x = ((x - 0x8000) * 0x1C0 / 480 + 0x8000) & ~0xF;
    } else {
        x = a3 * 16 + 0x7000;
    }
    W(0xB4) = x;
    W(0xB8) = -22477;
    W(0xBC) = 0;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x1000000C;
    g_1dde5d0 = 0;
    *(int *)&g_1dde5d0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
}
#pragma pop
