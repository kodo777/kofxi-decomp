#include "symbols.h"

/* FUN_0019c7d0 0x19C7D0, 32 bytes */
void FUN_0019c7d0(char *a, unsigned short i)
{
    short *p = (short *)(a + 0x100) + i * 4;
    p[0] = 0x42;
    p[2] = 0x258;
}
