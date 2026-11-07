#include "symbols.h"

/* FUN_0020d950 0x20D950, 176 bytes */
void FUN_0020d950(unsigned short *dst, unsigned char *src)
{
    int c = *src;
    if (c != 0) {
        do {
            if ((c & 0xff) == 0xe3) {
                unsigned short hi = src[1] << 8;
                unsigned short id = hi | src[2];
                *dst = FUN_0020d650(id);
                src += 3;
                dst++;
            } else {
                *dst = FUN_0020d600(c);
                src++;
                dst++;
            }
            c = *src;
        } while (c != 0);
    }
    *dst = 0xffff;
}
