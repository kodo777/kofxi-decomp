#include "symbols.h"

/* FUN_00180230 0x180230, 112 bytes */
short FUN_00180230(void *a0, unsigned char *p, unsigned char c)
{
    short r = 0;
    switch ((unsigned char)(c - 28)) {
    case 0:
        if (!(p[640] & 0x80))
            r = 1;
        break;
    case 1:
        if (!(p[640] & 0x40))
            r = 1;
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}
