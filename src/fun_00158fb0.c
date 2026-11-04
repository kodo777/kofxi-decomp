#include "symbols.h"

extern int FUN_00189e10(int);
extern int g_9b408c[][9];

/* FUN_00158fb0 0x158FB0, 128 bytes */
int FUN_00158fb0(int a0, char *a1)
{
    if (a1) {
        unsigned char *p = *(unsigned char **)(a1 + 16);
        p[793] |= 0x10;
        p[803] |= 0x10;
        p[813] |= 0x10;
        p[823] |= 0x10;
        g_9b408c[FUN_00189e10((*(unsigned *)(p + 220) & 0xc) >> 2) & 0xff][0] = 0;
    }
    return 0;
}
