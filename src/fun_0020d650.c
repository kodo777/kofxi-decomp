#include "symbols.h"

extern unsigned short g_39a6f0[];

/* FUN_0020d650 0x20D650, 112 bytes */
unsigned short FUN_0020d650(unsigned short id)
{
    unsigned short i;
    unsigned short *p = g_39a6f0;
    unsigned short c = *p;

    for (i = 0; c != 0xffff; i++) {
        if (id == c)
            return i;
        c = *++p;
    }
    if (id == 0x83b5)
        return 0x118;
    if (id == 0x83b6)
        return 0x119;
    return 0xfffe;
}
