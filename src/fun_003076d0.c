#include "symbols.h"
void gfx_flushStillPacket(void);

extern int g_1d11db8;
extern char g_1d11d50[];
void FUN_001017f0(void *p, int a);
void FUN_00101150(int a, int b);

/* gfx_drawStillImageTiles 0x3076D0, 304 bytes */
/* desc: Uploads and draws the still image as a grid of 5 by 4 tiles. */
void gfx_drawStillImageTiles(void)
{
    unsigned j, i;
    unsigned off;

    gfx_resetStillPacket();
    i = 0;
    off = 0;
    do {
        j = 0;
        do {
            FUN_001014c8(g_1d11d50, (g_1d11db0 << 9) + 0x3480, 4, 0, 0, 0, 0x80, 0x80);
            FUN_0010cee0(0);
            FUN_001017f0(g_1d11d50, g_1d11db8 + ((j + off) << 16));
            FUN_00101150(0, 0);
            gfx_drawStillTile(j, i);
            g_1d11db0 = g_1d11db0 + 1;
            if (g_1d11db0 == 2) {
                gfx_flushStillPacket();
                g_1d11db0 = 0;
            }
            j++;
        } while (j < 5);
        i++;
        off += 5;
    } while (i < 4);
    gfx_flushStillPacket();
    g_1d11db0 = 0;
}
