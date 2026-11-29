#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* gfx_drawUiPartSizedZAlpha 0x302B40, 96 bytes */
/* desc: Queues a UI quad from a source-rect record with caller-given depth, size and alpha. */
void gfx_drawUiPartSizedZAlpha(unsigned short *p, int a1, int a2, int a3, int a4, int a5, int a6)
{
    FUN_00302ea0(a1, a2 - 16, a3, a4, a5, p[0], p[1], p[2], p[3], a6, 0, ((unsigned char *)p)[8]);
}
