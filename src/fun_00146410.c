#include "symbols.h"

/* FUN_00146410 0x146410, 32 bytes */
int FUN_00146410(unsigned char *a, unsigned char *b)
{
    int t = *a;
    b[0x39f] |= t;
    return 1;
}
