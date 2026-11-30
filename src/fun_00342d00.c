#include "symbols.h"

/* net_resetPingPongBar 0x342D00, 48 bytes */
/* desc: Resets the oscillating screen position and its phase counter used by a network screen. */
void net_resetPingPongBar(void)
{
    g_1de4360 = 0;
    g_1de4358 = 0x10E;
    g_1de4350 = g_1de4378;
}
