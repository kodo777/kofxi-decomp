#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019d030 0x19D030, 32 bytes */
void FUN_0019d030(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 23);
}

void func_0019D040(void)
{
}
