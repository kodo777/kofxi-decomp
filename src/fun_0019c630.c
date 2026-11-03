#include "symbols.h"

/* FUN_0019c630 0x19C630, 32 bytes */
void FUN_0019c630(char *a)
{
    a[0xf7] = 1;
    *(int *)(a + 0x498) |= 0x40;
}
