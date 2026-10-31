#include "symbols.h"

/* FUN_00162ff0 0x162FF0, 144 bytes */
short FUN_00162ff0(unsigned a)
{
    unsigned char s = (a & 0xC) >> 2;
    unsigned char t = ((a & 0x30) >> 4) * 2;
    int i;
    int e = t + 2;
    int n = 0;
    for (i = t; i < e; i++) {
        if (*(int *)((char *)g_sides + s * 0x248 + i * 4 + 0x90) == 0)
            n++;
    }
    return n;
}
