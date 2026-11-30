#include "symbols.h"

/* menu_drawYesNo 0x339FD0, 32 bytes */
/* desc: Draws the YES/NO choice at a fixed position using the current selection, for both the pause and main menus. */
void menu_drawYesNo(void)
{
    menu_drawYesNoAt(0xF8, 0xEC, g_1dde8e8);
}
