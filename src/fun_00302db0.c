#include "symbols.h"

/* pause_drawDimOverlaySlot1 0x302DB0, 80 bytes */
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* desc: Queues a half-transparent full-screen overlay using UI texture slot 1 for the pause task. */
void pause_drawDimOverlaySlot1(void)
{
    FUN_00302ea0(0, -16, -22497, 640, 480, 0, 0, 32, 32, 160, 0, 65);
}
