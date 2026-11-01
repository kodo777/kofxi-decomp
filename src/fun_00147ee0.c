#include "symbols.h"

extern void FUN_00173260(int a, int b);

/* FUN_00147ee0 0x147EE0, 48 bytes */
int FUN_00147ee0(int a0, char *p)
{
    FUN_00173260((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    return 0;
}
