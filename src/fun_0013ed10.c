#include "symbols.h"

/* side_checkGaugeLevel 0x13ED10, 160 bytes */
int side_checkGaugeLevel(int a, char *p)
{
    int idx;
    int lim;
    if (a < 5) {
        idx = 0;
        lim = (a + 1) * 7 * 16;
    } else {
        idx = 1;
        lim = (a - 4) * 7 * 16;
    }
    if ((&g_sides[(*(unsigned *)(p + 0xdc) & 0xc) >> 2].i38)[idx] >= lim) {
        *(unsigned short *)(p + 0x234) &= 0xfffd;
        return 1;
    }
    *(unsigned short *)(p + 0x234) |= 2;
    return 0;
}
