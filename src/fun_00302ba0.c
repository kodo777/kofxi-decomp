#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartAlpha 0x302BA0, 80 bytes */
/* desc: Queues a UI quad from a source-rect record at its own size and the default depth with a given alpha. */
void gfx_drawUiPartAlpha(unsigned short *p, int a1, int a2, int a3)
{
    gfx_queueUiQuad(a1, a2 - 16, -22477, p[2], p[3], p[0], p[1], p[2], p[3], a3, 0, ((unsigned char *)p)[8]);
}
