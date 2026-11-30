#include "symbols.h"

extern int g_1dfbe88;
extern unsigned short g_1dfbe96;

/* net_clearRecentListEntry 0x34A0B0, 176 bytes */
/* desc: Fills the selected recent-list entry (by mode 1 or 2) with 0xFF to clear it. */
void net_clearRecentListEntry(void)
{
    int i = g_1dfbe96 % 20;
    switch (g_1dfbe88) {
    case 1:
        FUN_001272d8(&g_9bef90[i], 0xFF, 32);
        break;
    case 2:
        FUN_001272d8(&g_9bece0[i], 0xFF, 32);
        break;
    default:
        g_1dfbe88 = 0;
        break;
    }
}
