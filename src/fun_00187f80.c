#include "symbols.h"

/* FUN_00187f80 0x187F80, 64 bytes */
int FUN_00187f80(char *p)
{
    unsigned short old;
    if (!(*(unsigned *)(p + 0x494) & 0x8000000)) {
        old = *(unsigned short *)(p + 0xf2);
        if (old != 0xffff) {
            *(unsigned short *)(p + 0xf2) = 0xffff;
            return (short)old;
        }
    }
    return -1;
}
