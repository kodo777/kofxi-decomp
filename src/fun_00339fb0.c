#include "symbols.h"

/* pause_drawYesNo 0x339FB0, 32 bytes */
/* desc: Draws the YES/NO choice at the fixed pause menu position using the current selection. */
void pause_drawYesNo(void)
{
    menu_drawYesNoAt(0xF8, 0xFE, g_1dde8e8);
}
