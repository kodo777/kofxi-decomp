#include "symbols.h"

/* FUN_00147020 0x147020, 32 bytes */
int FUN_00147020(unsigned short *a, char *b)
{
    *(int *)(b + 0x410) |= 0x80;
    *(unsigned short *)(b + 0x422) = *a;
    return 1;
}
