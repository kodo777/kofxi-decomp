#include "symbols.h"

extern int director_isCtrlActive(int a, int b);

/* hud_syncComboTaskPause 0x1924D0, 576 bytes */
/* desc: Sets or clears a halfword flag on entries 21 to 36 depending on whether entry 7 or 8 is active. */
void hud_syncComboTaskPause(void)
{
    if (director_isCtrlActive(7, 2) != 0 || director_isCtrlActive(8, 2) != 0) {
        FUN_00323510(21, 1, 2);
        FUN_00323510(22, 1, 2);
        FUN_00323510(23, 1, 2);
        FUN_00323510(24, 1, 2);
        FUN_00323510(25, 1, 2);
        FUN_00323510(26, 1, 2);
        FUN_00323510(27, 1, 2);
        FUN_00323510(28, 1, 2);
        FUN_00323510(29, 1, 2);
        FUN_00323510(30, 1, 2);
        FUN_00323510(31, 1, 2);
        FUN_00323510(32, 1, 2);
        FUN_00323510(33, 1, 2);
        FUN_00323510(34, 1, 2);
        FUN_00323510(35, 1, 2);
        FUN_00323510(36, 1, 2);
    } else {
        FUN_00323510(21, 0, 2);
        FUN_00323510(22, 0, 2);
        FUN_00323510(23, 0, 2);
        FUN_00323510(24, 0, 2);
        FUN_00323510(25, 0, 2);
        FUN_00323510(26, 0, 2);
        FUN_00323510(27, 0, 2);
        FUN_00323510(28, 0, 2);
        FUN_00323510(29, 0, 2);
        FUN_00323510(30, 0, 2);
        FUN_00323510(31, 0, 2);
        FUN_00323510(32, 0, 2);
        FUN_00323510(33, 0, 2);
        FUN_00323510(34, 0, 2);
        FUN_00323510(35, 0, 2);
        FUN_00323510(36, 0, 2);
    }
}
