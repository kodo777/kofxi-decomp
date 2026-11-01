#include "symbols.h"

extern short *FUN_00321f90(int a, int b);

/* FUN_00323510 0x323510, 48 bytes */
void FUN_00323510(int a0, short a1, int a2)
{
    short *p = FUN_00321f90(a0, a2);
    p[5] = a1;
}
