#include "symbols.h"

extern unsigned char FUN_0014e3f0(int, int);

/* FUN_0017aa00 0x17AA00, 80 bytes */
void *FUN_0017aa00(unsigned char *a0, unsigned char *a1)
{
    a1[190] = FUN_0014e3f0(a0[2] | 0x400, 0);
    return a0 + 4;
}
