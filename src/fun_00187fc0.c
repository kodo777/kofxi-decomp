#include "symbols.h"

/* FUN_00187fc0 0x187FC0, 64 bytes */
int FUN_00187fc0(char *p)
{
    unsigned short old;
    if (!(*(unsigned *)(p + 0x494) & 0x8000000)) {
        old = *(unsigned short *)(p + 0xf4);
        if (old != 0xffff) {
            *(unsigned short *)(p + 0xf4) = 0xffff;
            return (short)old;
        }
    }
    return -1;
}
