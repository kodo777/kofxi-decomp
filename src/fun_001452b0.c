#include "symbols.h"

/* FUN_001452b0 0x1452B0, 32 bytes */
int FUN_001452b0(unsigned short *a, char *b)
{
    ((unsigned short *)(b + 0x406))[a[0]] = a[1];
    return 2;
}
