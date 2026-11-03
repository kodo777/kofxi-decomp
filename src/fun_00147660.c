#include "symbols.h"

/* FUN_00147660 0x147660, 32 bytes */
int FUN_00147660(void *a, char *b)
{
    *(unsigned int *)(b + 0x270) |= 0x80000;
    return 0;
}
