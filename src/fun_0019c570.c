#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019c570 0x19C570, 96 bytes */
void FUN_0019c570(char *a0)
{
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
    array_setS16((short *)(a0 + 652), 0, 23);
    *(int *)(a0 + 0x49C) |= 0x4000000;
}
