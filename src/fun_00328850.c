#include "symbols.h"

/* FUN_00328850 0x328850, 16 bytes */
int FUN_00328850(unsigned short *a, unsigned char *b)
{
    *(unsigned short *)(b + 40) = *a;
    return 1;
}
