#include "symbols.h"

/* net_disconnectWaitUpLoop 0x346390, 64 bytes */
/* desc: Waits for interface state 6 and then brings the interface down. */
void net_disconnectWaitUpLoop(void)
{
    if (FUN_00221a58(g_3d40a8) == 6) {
        net_disconnectStop();
    }
}
