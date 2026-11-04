#include "symbols.h"

extern unsigned short *FUN_00321f90(int a, int b);

/* FUN_003283d0 0x3283D0, 64 bytes */
int FUN_003283d0(unsigned short *a0, unsigned char *a1)
{
    unsigned short *p = FUN_00321f90(*(unsigned short *)(a1 + 18), *(short *)(a1 + 20));
    p[8] = *a0;
    return 1;
}
