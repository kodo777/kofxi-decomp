#include "symbols.h"

/* pause_drawDimOverlaySlot0 0x302D60, 80 bytes */
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* desc: Queues a half-transparent full-screen overlay using UI texture slot 0 for the pause task. */
void pause_drawDimOverlaySlot0(void)
{
    FUN_00302ea0(0, -16, -22497, 640, 480, 0, 0, 32, 32, 160, 0, 64);
}
