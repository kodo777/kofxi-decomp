#include "symbols.h"

extern void sys_swapIopModules(void);
extern void FUN_002099d0(void (*fn)(void));

/* net_disconnectExit 0x346460, 48 bytes */
/* desc: Swaps IOP modules and returns to the boot menu. */
void net_disconnectExit(void)
{
    sys_swapIopModules();
    FUN_002099d0(net_bootMenuReturnInit);
}
