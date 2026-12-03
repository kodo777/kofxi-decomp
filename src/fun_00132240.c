#include "symbols.h"

extern unsigned char g_415aa0[64];

/* menu_clearRandomTeamWork 0x132240, 80 bytes */
/* desc: Zeroes the 64-byte buffer at g_415aa0 (just before the random team table) at the start of menu_buildRandomTeams. */
void menu_clearRandomTeamWork(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        g_415aa0[i] = 0;
    }
}
