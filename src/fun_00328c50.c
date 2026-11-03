#include "symbols.h"

/* FUN_00328c50 0x328c50, 32 bytes */
int FUN_00328c50(unsigned short *a0, char *a1)
{
    *(unsigned int *)(a1 + 0x138) = (a0[0] << 16) | a0[1];
    return 2;
}
