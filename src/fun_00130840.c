#include "symbols.h"
#include "challenge.h"

/* menu_buildCharaUnlockMask 0x130840, 320 bytes */
/* desc: builds g_415a98 from save and challenge flags; the chara availability check tests its bits */
void menu_buildCharaUnlockMask(void)
{
    g_415a98 = 0;
    if (g_gameMode == GM_NETWORK_13 && net_getMatchRule() == 0)
        return;
    g_415a98 = g_9bec80 & 0x1f;
    g_415a98 = g_415a98 | (unsigned short)(g_9bec80 & 0x3f80);
    if (g_gameMode == GM_NETWORK_13 && net_getMatchRule() == 1)
        return;
    g_415a98 = g_415a98 | (unsigned short)(g_9bec80 & 0x60);
    if (g_gameMode == GM_CHALLENGE) {
        if (g_challenge.flags & 0x200)
            g_415a98 = g_415a98 | 0x80;
        if (g_challenge.flags & 0x400)
            g_415a98 = g_415a98 | 0x100;
        if (g_challenge.flags & 0x800)
            g_415a98 = g_415a98 | 0x400;
        if (g_challenge.flags & 0x1000)
            g_415a98 = g_415a98 | 0x800;
    }
}
