#include "symbols.h"

/* side_getMemberM01 0x18B4B0, 64 bytes */
unsigned char side_getMemberM01(unsigned int a)
{
    return g_sides[(a & 0xc) >> 2].member[(a & 0x30) >> 4].m01;
}
