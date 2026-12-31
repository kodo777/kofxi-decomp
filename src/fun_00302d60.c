#include "symbols.h"

/* pause_drawDimOverlaySlot0 0x302D60, 80 bytes */
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

/* desc: Queues a half-transparent full-screen overlay using UI texture slot 0 for the pause task. */
void pause_drawDimOverlaySlot0(void)
{
    gfx_queueUiQuad(0, -16, -22497, 640, 480, 0, 0, 32, 32, 160, 0, 64);
}
