#include "symbols.h"

/* FUN_00144330 0x144330, 32 bytes */
int FUN_00144330(unsigned short *a, char *b)
{
    *(unsigned short *)(b + 0x42e) = *a;
    *(unsigned short *)(b + 0x42e) |= 0xf000;
    return 1;
}
