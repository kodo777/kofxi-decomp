#include "symbols.h"

/* FUN_0018a210 0x18A210, 64 bytes */
short FUN_0018a210(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].member[(a & 0x30) >> 4].s08;
}
