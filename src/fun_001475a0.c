#include "symbols.h"

/* FUN_001475a0 0x1475A0, 32 bytes */
int FUN_001475a0(void *a, char *b)
{
    *(unsigned int *)(b + 0x490) &= ~1;
    return 0;
}
