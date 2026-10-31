#include "symbols.h"

/* FUN_0019c530 0x19C530, 64 bytes */
void FUN_0019c530(char *a0, unsigned short a1)
{
    char *p = (char *)(a1 * 8) + (int)a0;
    *(short *)(p + 0x100) = 0x243;
    *(short *)(p + 0x104) = 0x12C;
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
}
