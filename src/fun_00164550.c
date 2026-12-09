#include "symbols.h"
#include "scene.h"

/* bullet_findFreeSlot 0x164550, 144 bytes */
/* desc: returns the first zero index in the side's wc0 table, or -1 */
short bullet_findFreeSlot(unsigned int arg)
{
    int i = 0;
    unsigned char s = (arg & 0xc) >> 2;
    int *p = (int *)&g_sides[s];
    while (i < (g_settings.arcadeMode == 1 ? 8 : 16)) {
        if (p[0xc0 / 4] == 0)
            return (short)i;
        p++;
        i++;
    }
    return -1;
}
