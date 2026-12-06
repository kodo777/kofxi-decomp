#include "symbols.h"

/* FUN_001800f0 0x1800F0, 48 bytes */
void FUN_001800f0(Actor *p)
{
    p->flags494 &= 0xFF81FFFF;
    p->flags494 |= 0x60000;
}
