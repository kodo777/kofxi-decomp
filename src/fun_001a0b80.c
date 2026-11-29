#include "symbols.h"

/* side_clearEntryState 0x1A0B80, 64 bytes */
/* desc: zeroes a side's entry state and removes it from the previous-players mask */
void side_clearEntryState(unsigned char slot)
{
    g_9bdab8[slot] = 0;
    g_9bdb00 &= ~(1 << slot);
}
