#include "symbols.h"

/* FUN_001a0b80 0x1A0B80, 64 bytes */
void FUN_001a0b80(unsigned char slot)
{
    g_9bdab8[slot] = 0;
    g_9bdb00 &= ~(1 << slot);
}
