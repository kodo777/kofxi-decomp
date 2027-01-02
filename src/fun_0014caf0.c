#include "symbols.h"

extern unsigned char g_35e068;
extern unsigned char g_35e350[];
void snd_playBgm();   /* K&R-style, as its definition (0x14CB80) */

/* snd_playBgmByListIndex 0x14CAF0, 48 bytes */
/* desc: Plays the BGM found at an index of the track list, as chosen in the sound settings scene. */
void snd_playBgmByListIndex(int a)
{
    a &= 0x3F;
    g_35e068 = a;
    snd_playBgm(g_35e350[a] | 0x400);
}
