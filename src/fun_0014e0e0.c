#include "symbols.h"

extern void snd_startSeOnChannel(int a, unsigned char b, int c);
extern unsigned char g_415cd8;

/* snd_playJoinSe 0x14E0E0, 80 bytes */
/* desc: Plays effect 0x13F, alternating between two channels, when a side joins. */
void snd_playJoinSe(void)
{
    g_415cd8 = g_415cd8 & 1;
    snd_startSeOnChannel(0x13F, g_415cd8 + 22, 0);
    g_415cd8 = g_415cd8 + 1;
}
