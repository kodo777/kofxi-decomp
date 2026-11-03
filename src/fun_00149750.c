#include "symbols.h"

/* FUN_00149750 0x149750, 144 bytes */
int FUN_00149750(unsigned short *a, unsigned char *b)
{
    unsigned int x = a[0];
    unsigned int y = a[1];

    switch (x) {
    case 0:
        break;
    case 1:
        b[0x8c] &= 0xf7;
        break;
    case 2:
        b[0x8c] |= 0x8;
        break;
    }
    switch (y & 0xffff) {
    case 0:
        break;
    case 1:
        b[0x8c] &= 0xfb;
        break;
    case 2:
        b[0x8c] |= 0x4;
        break;
    }
    return 2;
}
