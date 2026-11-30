#include "symbols.h"

/* snd_resolveSeGroup2From2A 0x14D9E0, 96 bytes */
/* desc: Maps a sound code to group 2 effect 0x2A, 0x2B or 0x2C according to its low byte. */
unsigned snd_resolveSeGroup2From2A(unsigned a, unsigned char c)
{
    c = 42;
    switch ((unsigned char)a) {
    case 2: break;
    case 3: c += 1; break;
    case 4: c += 2; break;
    default: break;
    }
    return (a & ~0xFFF) | (c | 0x200);
}
