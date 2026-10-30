#include "symbols.h"

/* FUN_0018ade0 0x18ADE0, 48 bytes */
unsigned short FUN_0018ade0(unsigned int arg)
{
    return g_sides[(arg & 0xc) >> 2].h12;
}
