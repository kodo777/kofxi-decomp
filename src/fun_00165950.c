#include "symbols.h"

/* counters_clear 0x165950, 80 bytes */
void counters_clear(void)
{
    short i;
    for (i = 0; i < 16; i += 8) {
        g_9b47e0[i + 0] = 0;
        g_9b47e0[i + 1] = 0;
        g_9b47e0[i + 2] = 0;
        g_9b47e0[i + 3] = 0;
        g_9b47e0[i + 4] = 0;
        g_9b47e0[i + 5] = 0;
        g_9b47e0[i + 6] = 0;
        g_9b47e0[i + 7] = 0;
    }
}
