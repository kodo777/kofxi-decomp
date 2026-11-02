#include "symbols.h"

extern signed char g_1dcf2a0;
extern void FUN_00329920(int);

/* FUN_003298d0 0x3298D0, 80 bytes */
void FUN_003298d0(int a)
{
    if (g_1dcf2a0 != 0) {
        side_setReady();
        scene_change(FUN_00329920, a);
    }
}
