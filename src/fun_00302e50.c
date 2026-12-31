#include "symbols.h"

extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartSizedAlpha 0x302E50, 80 bytes */
/* desc: Queues a UI quad from a source-rect record with a given size and alpha at the default depth. */
void gfx_drawUiPartSizedAlpha(unsigned short *p, int a1, int a2, int a3, int a4, int a5)
{
    gfx_queueUiQuad(a1, a2 - 16, -22477, a3, a4, p[0], p[1], p[2], p[3], a5, 0, ((unsigned char *)p)[8]);
}
