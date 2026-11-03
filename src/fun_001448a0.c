#include "symbols.h"

/* FUN_001448a0 0x1448A0, 112 bytes */
int FUN_001448a0(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 1108) = a[0];
    *(unsigned short *)(b + 1110) = a[1];
    *(short *)(b + 1112) = (int)((float)(unsigned int)a[2] * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x10;
    return 3;
}
