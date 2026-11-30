#include "symbols.h"

extern unsigned char g_35e068;
extern unsigned char g_35e350[];
void FUN_0014cb80(int id);

/* snd_playBgmByListIndex 0x14CAF0, 48 bytes */
/* desc: Plays the BGM found at an index of the track list, as chosen in the sound settings scene. */
void snd_playBgmByListIndex(int a)
{
    a &= 0x3F;
    g_35e068 = a;
    FUN_0014cb80(g_35e350[a] | 0x400);
}
