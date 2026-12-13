#include "symbols.h"
void FUN_001b4a30(int a, int b);
void FUN_001bb010(int a, int b);
void FUN_001bc0e0(int a, void (*f)(void));

extern int g_8fe4c0;
void snd_setBgmTrackVolume(unsigned char a);
void FUN_005072c0(void);

/* snd_playBgmFromMemory 0x14CB20, 96 bytes */
/* desc: Like snd_playBgm but restarts the BGM player on an in-memory data block instead of an AFS track. */
void snd_playBgmFromMemory(unsigned char a)
{
    snd_setBgmTrackVolume(a);
    FUN_001bb010(g_8fe4c0, 1);
    FUN_001b4a30(g_8fe4c0, 0);
    FUN_001bc0e0(g_8fe4c0, FUN_005072c0);
    FUN_001bb010(g_8fe4c0, 0);
}
