#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartZAlpha 0x302CB0, 96 bytes */
/* desc: Queues a UI quad from a source-rect record at its own size with a given depth and alpha. */
void gfx_drawUiPartZAlpha(unsigned short *p, int a1, int a2, int a3, int a4)
{
    gfx_queueUiQuad(a1, a2 - 16, a3, p[2], p[3], p[0], p[1], p[2], p[3], a4, 0, ((unsigned char *)p)[8]);
}
