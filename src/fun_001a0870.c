#include "symbols.h"

/* side_incContinueCount 0x1A0870, 64 bytes */
/* desc: increments a side's continue counter if that side is in the previous-players mask */
void side_incContinueCount(unsigned char slot)
{
    if (g_9bdb00 & (1 << slot)) {
        g_9bda90[slot]++;
    }
}
