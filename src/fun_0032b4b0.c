#include "symbols.h"

/* FUN_0032b4b0 0x32B4B0, 48 bytes */
int FUN_0032b4b0(unsigned short *a, unsigned short *b)
{
    unsigned short i = a[0];
    unsigned short n = a[1];
    b[i + 0x121] += n;
    return 2;
}
