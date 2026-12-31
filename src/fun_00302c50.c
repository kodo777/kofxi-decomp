#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartZ 0x302C50, 96 bytes */
/* desc: Draws a UI part rectangle at a position with a given depth at full alpha. */
void gfx_drawUiPartZ(unsigned short *p, int a1, int a2, int a3)
{
    gfx_queueUiQuad(a1, a2 - 16, a3, p[2], p[3], p[0], p[1], p[2], p[3], 255, 0, ((unsigned char *)p)[8]);
}
