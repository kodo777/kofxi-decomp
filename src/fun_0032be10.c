#include "symbols.h"

/* FUN_0032be10 0x32BE10, 64 bytes */
int FUN_0032be10(unsigned short *a, unsigned char *b)
{
    switch (*a) {
    case 0:
        b[0x78] |= 2;
        break;
    case 1:
        b[0x78] &= 0xFD;
        break;
    }
    return 1;
}
