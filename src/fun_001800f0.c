#include "symbols.h"

/* FUN_001800f0 0x1800F0, 48 bytes */
void FUN_001800f0(int *p)
{
    p[0x494 / 4] &= 0xFF81FFFF;
    p[0x494 / 4] |= 0x60000;
}
