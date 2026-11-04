#include "symbols.h"


/* FUN_0018d890 0x18D890, 208 bytes */
int FUN_0018d890(unsigned short idx, unsigned int flags)
{
    int r;
    unsigned char i = g_charSlot[idx];
    if (flags & 0x8300) {
        r = g_charRes[i].f28;
    } else if (flags & 0x600C00) {
        r = g_charRes[i].f30;
    } else if (flags & 0x1803000) {
        r = g_charRes[i].f38;
    }
    return r;
}
