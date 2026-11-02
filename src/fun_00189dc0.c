#include "symbols.h"

extern void FUN_00161f40(int a);

/* FUN_00189dc0 0x189DC0, 80 bytes */
void FUN_00189dc0(void *p, int a, int b, int c, int d, int e)
{
    char *q = (char *)p;
    if (!(*(int *)(q + 0x498) & 0x20000000)) {
        FUN_00161f40(*(int *)(q + 0xdc));
        *(int *)(q + 0x498) |= 0x200;
    }
}
