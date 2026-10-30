#include "symbols.h"

/* FUN_001601a0 0x1601A0, 16 bytes */
int FUN_001601a0(unsigned short *p)
{
    return (p[7] & 0x80) != 0;
}
