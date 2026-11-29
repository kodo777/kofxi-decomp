#include "symbols.h"

/* gfx_drawUiFullScreenImage 0x302D10, 80 bytes */
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* desc: Queues an opaque 640x480 quad covering the whole screen with the shared UI texture flag. */
void gfx_drawUiFullScreenImage(void)
{
    FUN_00302ea0(0, -16, -22467, 640, 480, 0, 0, 640, 480, 255, 0, 16);
}
