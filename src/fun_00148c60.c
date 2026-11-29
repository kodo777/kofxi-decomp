#include "symbols.h"

/* bullet_cmdSetFacingFlag 0x148C60, 64 bytes */
/* desc: Script command that sets or clears the facing bit 2 of the byte at +0x8C according to its argument. */
int bullet_cmdSetFacingFlag(unsigned short *a, unsigned char *b)
{
    switch (*a) {
    case 0:
        b[0x8c] |= 2;
        break;
    case 1:
        b[0x8c] &= 0xfd;
        break;
    }
    return 1;
}
