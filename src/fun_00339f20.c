#include "symbols.h"

/* menu_drawYesNoCentered 0x339F20, 144 bytes */
/* desc: Draws the YES/NO choice with the second string drawing routine, both padded strings at one anchor point. */
void menu_drawYesNoCentered(int a, int b, int c)
{
    if (c != 0) {
        FUN_003397f0(a, b, s_404d88, 0);
        FUN_003397f0(a, b, s_404d90, 1);
    } else {
        FUN_003397f0(a, b, s_404da0, 1);
        FUN_003397f0(a, b, s_404da8, 0);
    }
}
