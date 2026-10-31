/* NON-MATCHING best attempt: 63.8% best: only instruction scheduling of the 3rd lui/addiu/addu differs (target interleaves lui v1 later). Tried store permutations, unsigned off, struct-array form (worse). */
#include "symbols.h"

/* FUN_001a3130 0x1A3130, 80 bytes */
void FUN_001a3130(unsigned char a)
{
    unsigned off = a * 0xA0;
    *(unsigned short *)((char *)&g_9be8d2 + off) = 0;
    *(unsigned short *)((char *)&g_9be8e4 + off) = 0;
    *(unsigned short *)((char *)&g_9be8dc + off) = 0;
}
