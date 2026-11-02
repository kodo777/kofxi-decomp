#include "symbols.h"

/* side_resetByMode 0x1A0C00, 112 bytes */
void side_resetByMode(void)
{
    g_9bdae0 &= 0xFC;
    g_9bdad8 &= 0xFC;
    switch (g_gameMode) {
    case GM_ENDLESS:
    case GM_CHALLENGE:
        g_9bdad8 = 1 << (g_9e9720 ^ 1);
        break;
    default:
        break;
    }
}
