#include "symbols.h"

/* FUN_00328300 0x328300, 48 bytes */
int FUN_00328300(unsigned short *a, unsigned short *b)
{
    b[7] = b[7] + 1;
    if (b[7] >= *a) {
        b[7] = 0;
        return 0x401;
    }
    return 0x101;
}
