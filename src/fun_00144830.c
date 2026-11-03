#include "symbols.h"

/* FUN_00144830 0x144830, 112 bytes */
int FUN_00144830(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 1084) = a[0];
    *(unsigned short *)(b + 1086) = a[1];
    *(short *)(b + 1088) = (int)((float)(unsigned int)a[2] * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x1;
    return 3;
}
