#include "symbols.h"

/* fun_0014b030 0x14B030, 96 bytes */
/* desc: Loads the character sound bank of each side's member selected by the side's b03 index. */
void snd_loadActiveCharaBanks(void)
{
    snd_loadSideCharaBank(g_sides[0].member[g_sides[0].b03].m01, 0);
    snd_loadSideCharaBank(g_sides[1].member[g_sides[1].b03].m01, 1);
}
