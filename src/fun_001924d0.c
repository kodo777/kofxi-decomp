#include "symbols.h"

extern int director_isCtrlActive(int a, int b);

/* hud_syncComboTaskPause 0x1924D0, 576 bytes */
/* desc: Sets or clears a halfword flag on entries 21 to 36 depending on whether entry 7 or 8 is active. */
void hud_syncComboTaskPause(HudCtrlWork *w)
{
    if (director_isCtrlActive(7, 2) != 0 || director_isCtrlActive(8, 2) != 0) {
        director_setCtrlHidden(21, 1, 2);
        director_setCtrlHidden(22, 1, 2);
        director_setCtrlHidden(23, 1, 2);
        director_setCtrlHidden(24, 1, 2);
        director_setCtrlHidden(25, 1, 2);
        director_setCtrlHidden(26, 1, 2);
        director_setCtrlHidden(27, 1, 2);
        director_setCtrlHidden(28, 1, 2);
        director_setCtrlHidden(29, 1, 2);
        director_setCtrlHidden(30, 1, 2);
        director_setCtrlHidden(31, 1, 2);
        director_setCtrlHidden(32, 1, 2);
        director_setCtrlHidden(33, 1, 2);
        director_setCtrlHidden(34, 1, 2);
        director_setCtrlHidden(35, 1, 2);
        director_setCtrlHidden(36, 1, 2);
    } else {
        director_setCtrlHidden(21, 0, 2);
        director_setCtrlHidden(22, 0, 2);
        director_setCtrlHidden(23, 0, 2);
        director_setCtrlHidden(24, 0, 2);
        director_setCtrlHidden(25, 0, 2);
        director_setCtrlHidden(26, 0, 2);
        director_setCtrlHidden(27, 0, 2);
        director_setCtrlHidden(28, 0, 2);
        director_setCtrlHidden(29, 0, 2);
        director_setCtrlHidden(30, 0, 2);
        director_setCtrlHidden(31, 0, 2);
        director_setCtrlHidden(32, 0, 2);
        director_setCtrlHidden(33, 0, 2);
        director_setCtrlHidden(34, 0, 2);
        director_setCtrlHidden(35, 0, 2);
        director_setCtrlHidden(36, 0, 2);
    }
}
