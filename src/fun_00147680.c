#include "symbols.h"

/* FUN_00147680 0x147680, 32 bytes */
int FUN_00147680(void *a, char *b)
{
    *(unsigned int *)(b + 0x270) &= ~0x80000;
    return 0;
}
