#include "symbols.h"

extern unsigned char g_35c2e0[];
extern unsigned char *actor_getCharBattleTable(int a, int b);

/* actor_getPaletteRowFlags 0x12E830, 144 bytes */
/* desc: Returns the flag byte of a character's palette row from battle table 6, or from the default table; bit 7 lets colour
 * effects replace the row. */
unsigned char actor_getPaletteRowFlags(unsigned short a, unsigned char b)
{
    unsigned char *p;
    if (a != 0x30) {
        if (b >= 15) {
            b &= 0xf;
        }
        p = actor_getCharBattleTable(a, 6);
        if (p != 0) {
            return p[b];
        }
        return g_35c2e0[b];
    } else {
        return g_35c2e0[b];
    }
}
