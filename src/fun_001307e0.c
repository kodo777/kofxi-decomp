#include "symbols.h"

/* scene_setRankingPages 0x1307E0, 32 bytes */
/* desc: stores the two indices that pick which pages the ranking sequence shows */
void scene_setRankingPages(unsigned char a, unsigned char b)
{
    g_4155d8 = a;
    g_4155d0 = b;
}
