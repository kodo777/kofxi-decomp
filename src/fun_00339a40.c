#include "symbols.h"

/* fun_00339a40 0x339A40, 80 bytes */
/* desc: Sets the practice settings cursor to row 11 and resets the menu state and input lists when returning to settings from the
 * practice pause menu. */
void practice_reopenSettingsMenu(void)
{
    g_1dde8f0 = 11;
    g_1dde818 = 0;
    practice_clearInputPlayFlags();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
