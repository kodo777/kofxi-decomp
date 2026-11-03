#include "symbols.h"

/* FUN_00181d40 0x181D40, 16 bytes */
int FUN_00181d40(char *p)
{
    return (*(unsigned int *)(p + 1176) & 0x20) != 0;
}
