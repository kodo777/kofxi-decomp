#include "symbols.h"

/* side_getMemberExtraTask 0x162F60, 96 bytes */
int side_getMemberExtraTask(unsigned a, unsigned char b)
{
    unsigned char s = (a & 0xC) >> 2;
    unsigned char t = ((a & 0x30) >> 4) * 2;
    int v = g_sides[s].wa8[t + b];
    return v ? v : 0;
}
