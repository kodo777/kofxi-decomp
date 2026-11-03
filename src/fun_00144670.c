#include "symbols.h"

/* FUN_00144670 0x144670, 112 bytes */
int FUN_00144670(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1102) = a[0];
    *(unsigned short *)(b + 1104) = a[1];
    v = a[2];
    *(short *)(b + 1106) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x8;
    return 3;
}
