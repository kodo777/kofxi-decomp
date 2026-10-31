#include "symbols.h"

/* FUN_001a08b0 0x1A08B0, 80 bytes */
void FUN_001a08b0(unsigned char slot)
{
    if ((g_9bdb00 & 3) == 3) {
        g_9bdaf0 |= g_9bdb00 & (unsigned char)~(1 << slot);
    }
}
