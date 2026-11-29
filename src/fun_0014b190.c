#include "symbols.h"

extern void snd_loadMemberBank(unsigned char a, int b, unsigned char c);

/* FUN_0014b190 0x14B190, 176 bytes */
void FUN_0014b190(void)
{
    snd_loadMemberBank(g_sides[0].member[0].m01, 0, g_sides[0].member[0].m10);
    snd_loadMemberBank(g_sides[0].member[1].m01, 1, g_sides[0].member[1].m10);
    snd_loadMemberBank(g_sides[0].member[2].m01, 2, g_sides[0].member[2].m10);
    snd_loadMemberBank(g_sides[1].member[0].m01, 3, g_sides[1].member[0].m10);
    snd_loadMemberBank(g_sides[1].member[1].m01, 4, g_sides[1].member[1].m10);
    snd_loadMemberBank(g_sides[1].member[2].m01, 5, g_sides[1].member[2].m10);
}
