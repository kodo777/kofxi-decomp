#include "symbols.h"

/* FUN_0012e8c0 0x12E8C0, 48 bytes */
int FUN_0012e8c0(unsigned int a)
{
    return (((a & 0x30) >> 4) + ((a & 0xc) >> 2) * 3) * 6 + 2;
}
