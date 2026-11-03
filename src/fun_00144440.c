#include "symbols.h"

/* FUN_00144440 0x144440, 32 bytes */
int FUN_00144440(void *a, char *b)
{
    *(unsigned short *)(b + 0x3A4) |= 0x10;
    return 0;
}
