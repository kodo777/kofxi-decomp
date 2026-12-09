#include "symbols.h"

/* bullet_countFreeSlots 0x1644C0, 144 bytes */
/* desc: counts zero entries in the side's wc0 table; bullet_create fails when there are none */
short bullet_countFreeSlots(unsigned a)
{
    short n = 0;
    int i;
    int *p = (int *)((char *)g_sides + (unsigned char)((a & 0xc) >> 2) * 0x248);
    for (i = 0; i < (g_settings.arcadeMode == 1 ? 8 : 16); p++, i++) {
        if (p[0xc0 / 4] == 0)
            n++;
    }
    return n;
}
