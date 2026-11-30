#include "symbols.h"

/* snd_getCharaSeOffset 0x14D2A0, 80 bytes */
/* desc: Returns 1 for four particular character ids and 0 otherwise, used as an offset into sound effect numbers. */
int snd_getCharaSeOffset(unsigned short *p)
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
