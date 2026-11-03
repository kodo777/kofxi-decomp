#include "symbols.h"

/* FUN_001491a0 0x1491A0, 32 bytes */
int FUN_001491a0(unsigned short *a, char *b)
{
    *(unsigned int *)(b + 0x410) |= 0x400;
    *(unsigned short *)(b + 0x428) = *a;
    return 1;
}
