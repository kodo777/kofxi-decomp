#include "symbols.h"

extern T_1dcd810 *FUN_00321fe0(int a, int b);

/* FUN_00327ca0 0x327CA0, 80 bytes */
unsigned short *FUN_00327ca0(unsigned short a, unsigned short b, int c)
{
    unsigned short *base = (unsigned short *)FUN_00321fe0(a, c)->a;
    unsigned int v = base[b + 5];
    return (unsigned short *)((char *)base + (unsigned short)(v >> 1) * 2);
}
