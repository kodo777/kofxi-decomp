#include "symbols.h"

/* hud_showSideMsgFlag80 0x191B60, 80 bytes */
/* desc: Starts the side's director control for event flag 0x80. */
void hud_showSideMsgFlag80(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(75, 1, 2);
        break;
    case 1:
        director_createCtrlTask(77, 1, 2);
        break;
    }
}
