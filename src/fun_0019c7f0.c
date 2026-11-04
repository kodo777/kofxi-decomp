#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019c7f0 0x19C7F0, 48 bytes */
void FUN_0019c7f0(char *a0)
{
    *(int *)(a0 + 1180) |= 0x78;
    array_setS16((short *)(a0 + 652), 0, 40);
}

void func_0019C810(void)
{
}
