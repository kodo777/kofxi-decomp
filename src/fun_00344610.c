#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));

/* net_netcnfConfirmTimedWaitInit 0x344610, 64 bytes */
/* desc: Sets a 60-frame timer and installs net_netcnfConfirmTimedWaitLoop as the next state. */
void net_netcnfConfirmTimedWaitInit(void)
{
    g_1dfbe90 = 60;
    FUN_002099d0(net_netcnfConfirmTimedWaitLoop);
    net_netcnfConfirmTimedWaitLoop();
}
