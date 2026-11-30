#include "symbols.h"

extern unsigned short pad_getSlotInput(int a, int b);

/* pad_getSlotButtonsAndDir 0x168420, 80 bytes */
/* desc: Combines the slot's button bits from input type 2 with the direction byte from input type 1. */
unsigned short pad_getSlotButtonsAndDir(int a)
{
    int hi = (unsigned short)(pad_getSlotInput(a, 2) & 0x3f00);
    return hi | (pad_getSlotInput(a, 1) & 0xff);
}
