#include "symbols.h"

/* FUN_00148c60 0x148C60, 64 bytes */
int FUN_00148c60(unsigned short *a, unsigned char *b)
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
