#include "symbols.h"

extern unsigned short *FUN_00321f90(int a, int b);

/* FUN_00328390 0x328390, 64 bytes */
int FUN_00328390(unsigned short *a0, short *a1)
{
    unsigned short *p = FUN_00321f90((unsigned short)a1[9], a1[10]);
    p[6] = a0[0];
    p[7] = a0[1];
    return 2;
}
