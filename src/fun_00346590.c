#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));

/* net_shutdownExit 0x346590, 80 bytes */
/* desc: Waits for interface state 7 or 8, swaps IOP modules and returns to the boot menu. */
void net_shutdownExit(void)
{
    int r = FUN_00221a58(g_3d40a8);
    if (r != 8) {
        if (r != 7)
            return;
    }
    sys_swapIopModules();
    FUN_002099d0(net_bootMenuReturnInit);
}
