#include "symbols.h"
extern void array_setS16(short *arr, int idx, short val);
void FUN_0019c790(char *p)
{
    *(int *)(p + 0x49c) &= 0xFFF7FFFF;
    array_setS16((short *)(p + 652), 0, 31);
}

void func_0019C7C0(void)
{
}
