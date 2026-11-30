#include "symbols.h"

extern void snd_startSeOnChannel(int a, unsigned char b, int c);
extern unsigned char g_415ce0;

/* snd_playSe13eFullVolume 0x14E130, 80 bytes */
/* desc: Plays effect 0x13E at full volume, alternating between two channels. */
void snd_playSe13eFullVolume(void)
{
    g_415ce0 = g_415ce0 & 1;
    snd_startSeOnChannel(0x13E, g_415ce0 + 24, 1);
    g_415ce0 = g_415ce0 + 1;
}
