#include "symbols.h"

/* desc: Draws the YES and NO strings at the given position with the arrow on the selected choice. */
void menu_drawYesNoAt(int a, int b, int c) {
    if (c != 0) {
        menu_drawText(a, b, s_404d68, 0);
        menu_drawText(a + 0x48, b, s_404d70, 1);
    } else {
        menu_drawText(a, b, s_404d78, 1);
        menu_drawText(a + 0x48, b, s_404d80, 0);
    }
}
