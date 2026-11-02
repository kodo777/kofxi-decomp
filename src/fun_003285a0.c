#include "symbols.h"

/* fun_003285a0 0x3285A0, 96 bytes */
int FUN_003285a0(unsigned short *src, unsigned short *dst)
{
    FUN_00328240(dst);
    dst[0x6a] &= 0xf87f;
    dst[0x6a] |= 0x80;
    dst[0] = src[0];
    dst[1] = src[1];
    return 2;
}
