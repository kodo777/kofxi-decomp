#include "symbols.h"


/* actor_getCharMoveTable 0x18D890, 208 bytes */
/* desc: Returns the character's table at +0x28, +0x30 or +0x38 according to the class flags. */
int actor_getCharMoveTable(unsigned short idx, unsigned int flags)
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
