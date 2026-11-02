#include "symbols.h"

extern short *FUN_00321f90(int a, int b);

/* FUN_00323820 0x323820, 64 bytes */
void FUN_00323820(int a0, short a1, short a2, int a3)
{
    short *p = FUN_00321f90(a0, a3);
    p[3] = a1;
    p[4] = a2;
}
