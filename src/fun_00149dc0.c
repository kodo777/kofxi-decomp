#include "symbols.h"

/* FUN_00149dc0 0x149DC0, 48 bytes */
int FUN_00149dc0(int a, unsigned char *p)
{
    if (a != 0) {
        p[0x8c] |= 0x10;
    } else {
        p[0x8c] &= 0xef;
    }
    return 1;
}
