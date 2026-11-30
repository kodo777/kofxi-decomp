#include "symbols.h"

/* hud_showSideMsgFlag4 0x191C00, 64 bytes */
/* desc: Starts the side's director control for event flag 0x4. */
void hud_showSideMsgFlag4(int a)
{
    if (a) {
        director_createCtrlTask(4, 1, 2);
    } else {
        director_createCtrlTask(3, 1, 2);
    }
}
