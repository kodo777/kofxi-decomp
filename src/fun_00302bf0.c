#include "symbols.h"
extern void gfx_queueUiQuadRotated(int, int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartRotated 0x302BF0, 96 bytes */
/* desc: Queues a rotated UI quad from a source-rect record with a given depth and angle. */
void gfx_drawUiPartRotated(unsigned short *p, int a1, int a2, int a3, int a4)
{
    gfx_queueUiQuadRotated(a1, a2 - 16, a3, p[2], p[3], p[0], p[1], p[2], p[3], 255, 0, ((unsigned char *)p)[8], a4);
}
