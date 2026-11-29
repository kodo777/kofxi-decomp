#include "symbols.h"

/* side_countFreeExtraSlots 0x162FF0, 144 bytes */
/* desc: counts zero entries among the member's two slots at side+0x90 */
short side_countFreeExtraSlots(unsigned a)
{
    unsigned char s = (a & 0xC) >> 2;
    unsigned char t = ((a & 0x30) >> 4) * 2;
    int i;
    int e = t + 2;
    int n = 0;
    for (i = t; i < e; i++) {
        if (*(int *)((char *)g_sides + s * 0x248 + i * 4 + 0x90) == 0)
            n++;
    }
    return n;
}
