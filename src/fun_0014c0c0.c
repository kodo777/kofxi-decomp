#include "symbols.h"
void FUN_001ba088(int a, int b);

extern int g_8fe4c0;
extern unsigned char g_35e058;
extern unsigned char g_9cb269;
extern unsigned char g_9cb26a;
extern int g_35e0b0[];
extern int g_415d90;

/* snd_setBgmTrackVolume 0x14C0C0, 112 bytes */
/* desc: Records the current BGM track number, picks its volume from the volume tables and applies it to the BGM player. */
void snd_setBgmTrackVolume(unsigned char a)
{
    g_35e058 = a;
    if (g_9cb269 != 0 && a > 0x24) {
        g_415d90 = g_35e0b0[g_9cb26a & 7];
    }
    FUN_001ba088(g_8fe4c0, g_415d90);
}
