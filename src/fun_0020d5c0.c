#include "symbols.h"

/* FUN_0020d5c0 0x20D5C0, 64 bytes */
unsigned short FUN_0020d5c0(unsigned short id)
{
    unsigned short i;
    unsigned short *p = g_39a390;

    for (i = 0; i < 284; i++, p++) {
        if (id == *p)
            return i;
    }
    return 0xfffe;
}
