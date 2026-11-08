#include "symbols.h"

/* FUN_0018a250 0x18A250, 160 bytes */
short FUN_0018a250(unsigned char side)
{
    short sum = 0;
    int i = 0;
    char *p;
    volatile unsigned char *n;
    if (g_sides[side].b05 > 0) {
        p = (char *)g_sides + side * 0x248;
        n = (unsigned char *)p + 5;
        do {
            short v = ((SideMember *)(p + 0x14c))->s08;
            if (v > -1) sum += v; else sum -= 1;
            i++;
            p += 0x20;
        } while (i < *n);
    }
    return sum;
}
