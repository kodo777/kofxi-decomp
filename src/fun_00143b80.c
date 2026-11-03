#include "symbols.h"

/* FUN_00143b80 0x143B80, 32 bytes */
int FUN_00143b80(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 1;
    *(unsigned short *)(b + 0x414) = *a;
    return 1;
}
