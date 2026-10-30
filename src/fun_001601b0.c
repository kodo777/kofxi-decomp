#include "symbols.h"

/* FUN_001601b0 0x1601B0, 16 bytes */
int FUN_001601b0(unsigned int *p)
{
    return (p[2] & 0x20) != 0;
}
