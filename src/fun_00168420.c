#include "symbols.h"

extern unsigned short FUN_00171b30(int a, int b);

/* FUN_00168420 0x168420, 80 bytes */
unsigned short FUN_00168420(int a)
{
    int hi = (unsigned short)(FUN_00171b30(a, 2) & 0x3f00);
    return hi | (FUN_00171b30(a, 1) & 0xff);
}
