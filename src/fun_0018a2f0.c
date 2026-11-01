#include "symbols.h"

extern unsigned char g_9bdaa0;

/* sides_getB06Mask 0x18A2F0, 416 bytes */
unsigned char sides_getB06Mask(void)
{
    unsigned char r = 0;
    int i;
    for (i = 0; i < g_9bdaa0; i++) {
        r |= (g_sides[i].b06 & 1) << i;
    }
    return r;
}
