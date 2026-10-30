#include "symbols.h"

/* FUN_001800d0 0x1800D0, 32 bytes */
void FUN_001800d0(int *p)
{
    p[0x494 / 4] |= 0x01800000;
}
