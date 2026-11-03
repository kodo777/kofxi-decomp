#include "symbols.h"

/* FUN_001491c0 0x1491C0, 32 bytes */
int FUN_001491c0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x200;
    *(unsigned short *)(b + 0x426) = *a;
    return 1;
}
