#include "symbols.h"


/* com_getCharRangeData 0x18DAD0, 112 bytes */
/* desc: Returns the indexed entry of the character's CPU table at +0x5C, falling back to entry 0. */
char *com_getCharRangeData(int unused, unsigned short a, unsigned char b)
{
    unsigned short *p = g_charRes[g_charSlot[a]].f5c;
    unsigned short v;
    if (p != 0) {
        v = p[b];
        if (v == 0xFFFF) v = p[0];
        return (char *)p + v;
    }
    return 0;
}
