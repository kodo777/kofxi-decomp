#include "symbols.h"

extern void FUN_00173260(int a, int b);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019cbb0 0x19CBB0, 80 bytes */
void FUN_0019cbb0(char *a0)
{
    FUN_00173260((*(unsigned *)(a0 + 0xdc) & 0xc) >> 2, 2);
    array_setS16((short *)(a0 + 652), 0, 19);
}
