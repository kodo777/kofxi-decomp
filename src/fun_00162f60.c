#include "symbols.h"

/* FUN_00162f60 0x162F60, 96 bytes */
int FUN_00162f60(unsigned a, unsigned char b)
{
    unsigned char s = (a & 0xC) >> 2;
    unsigned char t = ((a & 0x30) >> 4) * 2;
    int v = *(int *)((char *)g_sideWords + s * 0x248 + (t + b) * 4);
    return v ? v : 0;
}
