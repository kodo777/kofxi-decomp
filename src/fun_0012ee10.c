#include "symbols.h"

extern unsigned int g_411d18;
extern int g_4151f0;
extern unsigned short g_411df0[16][16];

/* gfx_cyclePalettes 0x12EE10, 224 bytes */
/* desc: every 4 frames rotates entries 1..15 of 16 palette rows unless a pause bit is set */
int gfx_cyclePalettes(void)
{
    int i, j;
    if (!(g_411d18 & 1)) {
        if (g_4151f0 >= 4) {
            for (i = 0; i < 16; i++) {
                unsigned short *p = (unsigned short *)g_411df0 + (i << 4);
                unsigned short first = p[1];
                for (j = 2; j < 16; j++) {
                    p[j - 1] = p[j];
                }
                p[15] = first;
            }
            g_4151f0 = 0;
        }
        g_4151f0++;
    }
    return 0;
}
