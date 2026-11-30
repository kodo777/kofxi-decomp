#include "symbols.h"

extern unsigned char snd_getCharaSeOffset(unsigned short *p);

/* snd_resolveSeCharaGroup1 0x14DDA0, 80 bytes */
/* desc: Maps a sound code to group 1 effect 0x30 or 0x31 according to the character. */
int snd_resolveSeCharaGroup1(int a, unsigned short **b)
{
    unsigned char c = 0x30;
    c += snd_getCharaSeOffset(*b);
    return (a & ~0xFFF) | (c | 0x100);
}
