#include "symbols.h"

/* FUN_0019cd60 0x19CD60, 48 bytes */
extern void array_setS16(short *arr, int idx, short val);

void FUN_0019cd60(char *p)
{
    *(int *)(p + 1180) |= 0x03C00000;
    array_setS16((short *)(p + 652), 0, 41);
}

void func_0019CD80(void)
{
}
