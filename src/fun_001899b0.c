#include "symbols.h"

/* FUN_001899b0 0x1899B0, 16 bytes */
void FUN_001899b0(unsigned char *p, short a, short b)
{
    *(short *)(p + 0x4F8) = a;
    *(short *)(p + 0x4F6) = b;
}
