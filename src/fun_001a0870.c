#include "symbols.h"

/* FUN_001a0870 0x1A0870, 64 bytes */
void FUN_001a0870(unsigned char slot)
{
    if (g_9bdb00 & (1 << slot)) {
        g_9bda90[slot]++;
    }
}
