#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* FUN_0019d070 0x19D070, 32 bytes */
void FUN_0019d070(char *a0)
{
    array_setS16((short *)(a0 + 652), 0, 32);
}

void func_0019D080(void)
{
}
