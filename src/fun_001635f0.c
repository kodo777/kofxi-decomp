#include "symbols.h"

/* FUN_001635f0 0x1635F0, 64 bytes */
int FUN_001635f0(unsigned a, unsigned char b)
{
    return *(int *)((char *)g_sideWords + ((a & 0xC) >> 2) * 0x248 + b * 4);
}
