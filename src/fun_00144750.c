#include "symbols.h"

/* FUN_00144750 0x144750, 112 bytes */
int FUN_00144750(unsigned short *a, char *b)
{
    unsigned int v;
    *(unsigned short *)(b + 1096) = a[0];
    *(unsigned short *)(b + 1098) = a[1];
    v = a[2];
    *(short *)(b + 1100) = (int)((float)v * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x4;
    return 3;
}
