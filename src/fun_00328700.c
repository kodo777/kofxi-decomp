#include "symbols.h"

/* FUN_00328700 0x328700, 64 bytes */
int FUN_00328700(int a0, unsigned char *p)
{
    FUN_00328240(p);
    *(unsigned short *)(p + 0xd4) &= 0xf87f;
    return 0;
}
