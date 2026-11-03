#include "symbols.h"

/* FUN_00144460 0x144460, 32 bytes */
int FUN_00144460(void *a, char *b)
{
    *(unsigned short *)(b + 0x3A4) &= 0xFFEF;
    return 0;
}
