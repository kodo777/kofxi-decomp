#include "symbols.h"

/* FUN_00144600 0x144600, 112 bytes */
int FUN_00144600(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1114) = a[0];
    *(unsigned short *)(b + 1116) = a[1];
    v = a[2];
    *(short *)(b + 1118) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x20;
    return 3;
}
