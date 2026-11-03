#include "symbols.h"

extern unsigned short FUN_0020d5c0(unsigned short id);

/* fun_0020d6c0 0x20D6C0, 112 bytes */
void FUN_0020d6c0(unsigned short *dst, unsigned short *src)
{
    while ((*src & 0xFF) != 0) {
        *dst = FUN_0020d5c0(*src);
        src++;
        dst++;
    }
    *dst = 0xFFFF;
}
