#include "symbols.h"

/* hud_showSideMsgFlag10 0x191C70, 48 bytes */
/* desc: Kills director control 7 and starts control 8 for event flag 0x10. */
void hud_showSideMsgFlag10(Task *t)
{
    director_killCtrlTask(7, 2);
    director_createCtrlTask(8, 1, 2);
}
