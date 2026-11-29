#include "symbols.h"

extern unsigned char g_415508;
extern unsigned char g_415510[];

/* gfx_resetDepthCounters 0x12F960, 96 bytes */
/* desc: Zeroes the per-layer, per-side counters used to offset draw depth and clears two related flags. */
void gfx_resetDepthCounters(void)
{
    int i, j;
    unsigned char *row, *p;
    i = 0;
    row = g_415510;
    do {
        j = 0;
        p = row;
        do {
            p[0] = 0;
            j++;
            p[1] = 0;
            p += 2;
        } while (j < 11);
        i++;
        row += 22;
    } while (i < 6);
    g_415598 = 0;
    g_415508 = 0;
}
