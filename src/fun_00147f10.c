#include "symbols.h"

extern void FUN_001732c0(int a, int b);

/* FUN_00147f10 0x147F10, 48 bytes */
int FUN_00147f10(int a0, char *p)
{
    FUN_001732c0((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    return 0;
}
