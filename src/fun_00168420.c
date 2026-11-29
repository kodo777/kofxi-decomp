#include "symbols.h"

extern unsigned short pad_getSlotInput(int a, int b);

/* FUN_00168420 0x168420, 80 bytes */
unsigned short FUN_00168420(int a)
{
    int hi = (unsigned short)(pad_getSlotInput(a, 2) & 0x3f00);
    return hi | (pad_getSlotInput(a, 1) & 0xff);
}
