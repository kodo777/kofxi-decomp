#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPart 0x302AE0, 96 bytes */
/* desc: Queues a quad for a texture part record at the given position with its own size and full alpha. */
void gfx_drawUiPart(unsigned short *p, int a1, int a2)
{
    gfx_queueUiQuad(a1, a2 - 16, -22477, p[2], p[3], p[0], p[1], p[2], p[3], 255, 0, ((unsigned char *)p)[8]);
}
