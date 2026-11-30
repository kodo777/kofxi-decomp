#include "symbols.h"

/* hud_showSideMsgFlag20 0x191B10, 80 bytes */
/* desc: Starts the side's director control for event flag 0x20. */
void hud_showSideMsgFlag20(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(5, 1, 2);
        break;
    case 1:
        director_createCtrlTask(6, 1, 2);
        break;
    }
}
