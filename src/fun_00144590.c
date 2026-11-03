#include "symbols.h"

/* FUN_00144590 0x144590, 112 bytes */
int FUN_00144590(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1090) = a[0];
    *(unsigned short *)(b + 1092) = a[1];
    v = a[2];
    *(short *)(b + 1094) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 2;
    return 3;
}
