#include "symbols.h"

/* FUN_0033c3d0 0x33C3D0, 144 bytes */
/* desc: 1 when the key word has both a low byte and a bit of 0x3F00 set, or a 0x3F00 part other than a single bit 8..12; else 0. */
int FUN_0033c3d0(k)   /* K&R-style definition: its caller (0x33BA50) passes an int unmasked */
    unsigned short k;
{
    if ((k & 0xFF) && (k & 0x3F00)) {
        return 1;
    }
    switch (k & 0x3F00) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
        return 0;
    case 0:
        break;
    default:
        return 1;
    }
    return 0;
}
