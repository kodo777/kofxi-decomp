#include "symbols.h"

/* side_flushPending 0x1A0D40, 128 bytes */
void side_flushPending(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        int bit = 1 << i;
        if (g_9bdb08 & bit) {
            side_resetRecord(i);
            g_9bdb08 &= ~bit;
        }
    }
}
