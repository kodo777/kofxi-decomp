#include "symbols.h"

/* FUN_001644c0 0x1644C0, 144 bytes */
short FUN_001644c0(unsigned a)
{
    short n = 0;
    int i;
    int *p = (int *)((char *)g_sides + (unsigned char)((a & 0xc) >> 2) * 0x248);
    for (i = 0; i < (g_settings.opt0 == 1 ? 8 : 16); p++, i++) {
        if (p[0xc0 / 4] == 0)
            n++;
    }
    return n;
}
