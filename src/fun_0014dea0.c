#include "symbols.h"

extern float rand_gameUnitFloat(void);

/* snd_resolveSeRandomGroup1 0x14DEA0, 176 bytes */
/* desc: Replaces a sound code with group 1 effect 10 or 11 chosen at random. */
unsigned int snd_resolveSeRandomGroup1(unsigned int a)
{
    unsigned char t = 2.0f * rand_gameUnitFloat();
    unsigned char c;
    if (t >= 2) t = 0;
    c = 10;
    c += t;
    return (a & ~0xFFF) | (c | 0x100);
}
