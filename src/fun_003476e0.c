#include "symbols.h"

/* net_drawCharGrid 0x3476E0, 240 bytes */
/* desc: Draws two 9 by 5 grids of consecutive glyph tiles for one character page of text entry. */
void net_drawCharGrid(int a0)
{
    int i, j, t;

    t = g_3d4c58[a0];

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 208, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            FUN_0020da70(j * 32 + 400, i * 32 + 128, 128, 128, 128, t);
            t++;
        }
    }
}
