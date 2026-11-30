#include "symbols.h"

/* menu_resetItemAnimState 0x3302F0, 64 bytes */
/* desc: Resets the shared step counters and flags used by animated menu items. */
void menu_resetItemAnimState(void)
{
    g_1dde810 = 0;
    g_1dde7d0 = 0;
    g_1dde7c8 = 0;
    g_1dde7c0 = 1;
    g_1dde7e8 = 0;
    g_1dde7e0 = 0;
}
