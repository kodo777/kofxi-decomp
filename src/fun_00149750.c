#include "symbols.h"

/* bullet_cmdSetFlags8cBits 0x149750, 144 bytes */
/* desc: Script command that independently keeps, clears or sets bits 8 and 4 of the byte at +0x8C. */
int bullet_cmdSetFlags8cBits(unsigned short *a, unsigned char *b)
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
