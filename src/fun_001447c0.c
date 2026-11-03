#include "symbols.h"

/* FUN_001447c0 0x1447c0, 112 bytes */
int FUN_001447c0(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 1120) = a[0];
    *(unsigned short *)(b + 1122) = a[1];
    *(short *)(b + 1124) = (int)((float)(unsigned int)a[2] * *(float *)(b + 148));
    *(unsigned short *)(b + 1132) |= 0x40;
    return 3;
}
