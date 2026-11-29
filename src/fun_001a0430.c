#include "symbols.h"

/* side_resetAll 0x1A0430, 128 bytes */
/* desc: clears the per-side entry state and continue count and resets all four side records */
void side_resetAll(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_9bdac0[i] = 0;
        g_9bdab8[i] = 0;
        g_9bda90[i] = 0;
        side_clearSlot(i);
    }
}
