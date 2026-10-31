#include "symbols.h"

/* FUN_0014d2a0 0x14D2A0, 80 bytes */
int FUN_0014d2a0(unsigned short *p)
{
    int r;
    switch (p[0x75]) {
    case 0xe:
    case 0x1d:
    case 0x24:
    case 0x25:
        r = 1;
        break;
    default:
        r = 0;
        break;
    }
    return r;
}
