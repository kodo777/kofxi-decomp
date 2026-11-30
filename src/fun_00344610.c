#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));

/* FUN_00344610 0x344610, 64 bytes */
void FUN_00344610(void)
{
    g_1dfbe90 = 60;
    FUN_002099d0(net_netcnfConfirmTimedWaitLoop);
    net_netcnfConfirmTimedWaitLoop();
}
