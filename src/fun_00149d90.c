#include "symbols.h"

/* FUN_00149d90 0x149D90, 48 bytes */
int FUN_00149d90(int a, unsigned char *p)
{
    if (a != 0) {
        p[0x8c] |= 0x20;
    } else {
        p[0x8c] &= 0xdf;
    }
    return 1;
}
