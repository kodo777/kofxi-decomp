#include "symbols.h"

/* hud_showSideMsgFlag1 0x191CA0, 16 bytes */
/* desc: Starts director control 1 for event flag 0x1. */
void hud_showSideMsgFlag1(Task *t)
{
    director_createCtrlTask(1, 1, 2);
}
