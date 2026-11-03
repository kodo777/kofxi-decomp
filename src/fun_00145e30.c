#include "symbols.h"

/* FUN_00145e30 0x145E30, 32 bytes */
int FUN_00145e30(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 132) = a[0];
    *(unsigned short *)(b + 134) = a[1];
    return 2;
}
