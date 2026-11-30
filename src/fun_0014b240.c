#include "symbols.h"
extern void snd_loadMemberBank(unsigned char a, int b, unsigned char c);

/* snd_reloadAllMemberBanks 0x14B240, 176 bytes */
/* desc: Resets the member bank state and loads the sound banks of all six team members. */
void snd_reloadAllMemberBanks(void)
{
    snd_resetMemberBanks();
    snd_loadMemberBank(g_sides[0].member[0].m01, 0, g_sides[0].member[0].m10);
    snd_loadMemberBank(g_sides[0].member[1].m01, 1, g_sides[0].member[1].m10);
    snd_loadMemberBank(g_sides[0].member[2].m01, 2, g_sides[0].member[2].m10);
    snd_loadMemberBank(g_sides[1].member[0].m01, 3, g_sides[1].member[0].m10);
    snd_loadMemberBank(g_sides[1].member[1].m01, 4, g_sides[1].member[1].m10);
    snd_loadMemberBank(g_sides[1].member[2].m01, 5, g_sides[1].member[2].m10);
}
