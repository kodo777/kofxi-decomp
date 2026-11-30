#include "symbols.h"

/* actor_resetDrawQueue 0x1738A0, 128 bytes */
/* desc: Clears the actor draw queue, its counters and related state. */
void actor_resetDrawQueue(void)
{
    int i;
    g_9b9e00 = 0;
    g_9b9df8 = 0;
    g_9b6dc8 = 0;
    g_9b6dc0 = 0;
    for (i = 0; i < 128; i++)
        g_9b6bc0[i] = 0;
    g_9b6bb8 = 0;
    g_9b6bb0 = 0;
    g_9b6ba8 = 0;
    g_9b6ba0 = 0;
}
