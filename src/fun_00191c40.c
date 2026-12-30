#include "symbols.h"

/* hud_showSideMsgFlag8 0x191C40, 48 bytes */
/* desc: Kills director control 8 and starts control 7 for event flag 0x8. */
void hud_showSideMsgFlag8(Task *t)
{
    director_killCtrlTask(8, 2);
    director_createCtrlTask(7, 1, 2);
}
