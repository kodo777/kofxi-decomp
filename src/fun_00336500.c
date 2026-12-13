#include "symbols.h"

extern void FUN_00208290(int c);

/* menu_enterCsetScreen 0x336500, 32 bytes */
/* desc: Clears the menu step and cursor globals, then jumps to FUN_00208290, the setup of the screen that loads the color set
 * (Cset) data. */
void menu_enterCsetScreen(int c)
{
    g_1dde818 = 0;
    g_1dde800 = 0;
    g_1dde7f8 = 0;
    FUN_00208290(c);
}
