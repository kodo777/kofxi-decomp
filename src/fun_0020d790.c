#include "symbols.h"

int FUN_0020d600(int c);

/* FUN_0020d790 0x20D790, 192 bytes */
void FUN_0020d790(int n, unsigned short *dst, unsigned char *src)
{
    int i = 0;
    for (; *src != 0; dst++) {
        if (i != 0) {
            if (i++ > n) break;
        }
        *dst = FUN_0020d600(*src);
        src++;
        if (*src == '.') {
            src++;
            i++;
            *dst += 0x20;
        }
    }
    *dst = 0xffff;
}
