#include "symbols.h"

/* FUN_00144480 0x144480, 48 bytes */
int FUN_00144480(unsigned short *a, char *b)
{
    unsigned short v = *a;
    if (v != 0) {
        b[0x3e9] = 1 << ((v & 0xffff) - 1);
    } else {
        b[0x3e9] = 0;
    }
    return 1;
}
