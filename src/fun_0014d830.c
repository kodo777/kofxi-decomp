#include "symbols.h"
extern float rand_gameUnitFloat(void);
/* snd_resolveSeRandomGroup2 0x14D830, 208 bytes */
/* desc: Replaces a sound code with a random one of three group 2 effects, or with -1 for no sound. */
int snd_resolveSeRandomGroup2(int a)
{
    unsigned char t = 5.0f * rand_gameUnitFloat();
    if (t >= 5) t = 0;
        switch (t) {
    case 0:
    case 1:
    case 2:
        a = (a & ~0xFFF) | (t | 0x200);
        break;
    default:
        a = -1;
        break;
    }
    return a;
}
