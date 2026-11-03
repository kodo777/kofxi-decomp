#include "symbols.h"

/* FUN_00143be0 0x143BE0, 32 bytes */
int FUN_00143be0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 8;
    *(unsigned short *)(b + 0x41a) = *a;
    return 1;
}
