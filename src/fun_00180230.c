#include "symbols.h"

/* FUN_00180230 0x180230, 112 bytes */
short FUN_00180230(void *a0, Actor *p, unsigned char c)
{
    short r = 0;
    switch ((unsigned char)(c - 28)) {
    case 0:
        if (!(p->b280 & 0x80))
            r = 1;
        break;
    case 1:
        if (!(p->b280 & 0x40))
            r = 1;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
