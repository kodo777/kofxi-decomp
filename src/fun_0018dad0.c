#include "symbols.h"


/* FUN_0018dad0 0x18DAD0, 112 bytes */
char *FUN_0018dad0(int unused, unsigned short a, unsigned char b)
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
