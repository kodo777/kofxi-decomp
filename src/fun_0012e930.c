#include "symbols.h"

extern int g_411d18;
extern unsigned short g_411d20[];
extern unsigned short g_35c258[];

/* gfx_initSolidPalettes 0x12E930, 144 bytes: 16 copies of each of the 6 words of g_35c258 into g_411d20, the first with
 * bit 15 clear and the rest with it set */
/* desc: Fills six 16-entry palettes at g_411d20 with one solid colour each (entry 0 without the 0x8000 bit) and clears the palette
 * cycling pause flags. */
int gfx_initSolidPalettes(void)
{
    int i;
    int j;
    unsigned short v;

    g_411d18 = 0;
    for (i = 0; (unsigned int)i < 6; i++) {
        for (j = 0; j < 16; j++) {
            v = g_35c258[i];
            if (j) {
                v |= 0x8000;
            } else {
                v &= 0x7FFF;
            }
            g_411d20[i * 16 + j] = v;
        }
    }
    return 1;
}
