#include "symbols.h"

/* FUN_00144420 0x144420, 32 bytes */
int FUN_00144420(void *a, char *b)
{
    *(int *)(b + 0x498) &= ~0x200;
    return 0;
}
