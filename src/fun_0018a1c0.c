#include "symbols.h"

/* sides_getCpuMask 0x18A1C0, 80 bytes */
/* desc: Returns a bit mask of the sides whose control type is 2 (CPU). */
unsigned char sides_getCpuMask(void)
{
    unsigned char mask = 0;
    int i;
    for (i = 0; i < 4; i++) {
        if (g_sides[i].b0a == 2) {
            mask |= (1 << i);
        }
    }
    return mask;
}
