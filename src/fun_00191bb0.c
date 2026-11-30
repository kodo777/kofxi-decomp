#include "symbols.h"

/* hud_showSideMsgFlag100 0x191BB0, 80 bytes */
/* desc: Starts the side's director control for event flag 0x100. */
void hud_showSideMsgFlag100(int a)
{
    switch (a) {
    case 0:
        director_createCtrlTask(0x4C, 1, 2);
        break;
    case 1:
        director_createCtrlTask(0x4E, 1, 2);
        break;
    }
}
