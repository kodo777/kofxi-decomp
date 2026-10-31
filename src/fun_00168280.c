#include "symbols.h"

/* FUN_00168280 0x168280, 96 bytes */
unsigned short FUN_00168280(unsigned short a0)
{
    short tbl[16] = { 0, 1, 2, 0, 4, 0x10, 0x40, 0, 8, 0x20, 0x80, 0, 0, 0, 0, 0 };
    return (a0 & 0x3f00) | ((unsigned char *)tbl)[(a0 & 0xf) * 2];
}
