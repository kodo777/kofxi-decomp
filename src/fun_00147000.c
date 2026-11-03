#include "symbols.h"

/* FUN_00147000 0x147000, 32 bytes */
int FUN_00147000(unsigned short *a, char *b)
{
    *(int *)(b + 0x410) |= 0x40;
    *(unsigned short *)(b + 0x420) = *a;
    return 1;
}
