#include "symbols.h"

extern unsigned char snd_getStageSurfaceType(short *p);
extern unsigned char snd_getCharaSeOffset(unsigned short *p);

/* snd_resolveSurfaceSeByChara 0x14DB80, 208 bytes */
/* desc: Builds a group 6 sound code from the character's sound offset and the stage surface type. */
unsigned int snd_resolveSurfaceSeByChara(unsigned int a, void **pp)
{
    unsigned int t = snd_getStageSurfaceType((short *)*pp);
    unsigned char r = 0;
    r += snd_getCharaSeOffset((unsigned short *)*pp);
    if (t != 0) {
        t = (unsigned char)(t - 1);
    }
    switch ((unsigned char)t) {
    case 2:
        r += (unsigned char)((unsigned char)t * 5 + 3);
        break;
    case 1:
        r += (unsigned char)((unsigned char)t * 5);
        break;
    case 0:
        break;
    }
    return (a & ~0xFFF) | (r | 0x600);
}
