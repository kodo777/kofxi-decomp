#include "symbols.h"

/* fun_0020d730 0x20D730, 96 bytes */
void FUN_0020d730(unsigned short *dst, unsigned char *src)
{
    while (*src != 0) {
        *dst = FUN_0020d600(*src);
        src++;
        dst++;
    }
    *dst = 0xffff;
}
