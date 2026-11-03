#include "symbols.h"

/* FUN_00146430 0x146430, 32 bytes */
int FUN_00146430(unsigned char *a, unsigned char *b)
{
    b[0x39f] &= ~*a;
    return 1;
}
