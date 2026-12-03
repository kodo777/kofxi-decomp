#include "symbols.h"

/* net_disconnectWaitStopLoop 0x346420, 64 bytes */
/* desc: Waits for interface state 7 or 8 and then finishes the disconnect. */
void net_disconnectWaitStopLoop(void)
{
    int v = FUN_00221a58(g_3d40a8);
    if (v != 8) {
        if (v != 7) {
            return;
        }
    }
    net_disconnectExit();
}
