#include "symbols.h"

/* FUN_00143ba0 0x143BA0, 32 bytes */
int FUN_00143ba0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 2;
    *(unsigned short *)(b + 0x416) = *a;
    return 1;
}
