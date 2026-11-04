#include "symbols.h"


/* FUN_0018d960 0x18D960, 240 bytes */
unsigned short *FUN_0018d960(unsigned int flags, unsigned short a, unsigned char b, unsigned short *p)
{
    unsigned char i = g_charSlot[a];
    unsigned short v;
    if (flags & 0x8300) {
        p = g_charRes[i].f2c;
    }
    if (flags & 0x600C00) {
        p = g_charRes[i].f34;
    }
    if (flags & 0x1803000) {
        p = g_charRes[i].f3c;
    }
    v = p[b];
    if (v == 0xffff) {
        v = p[0];
    }
    return (unsigned short *)((char *)p + v);
}
