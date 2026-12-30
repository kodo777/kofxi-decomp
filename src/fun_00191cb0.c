#include "symbols.h"

/* hud_showSideMsgFlag2 0x191CB0, 64 bytes */
/* desc: Starts director control 2 for event flag 0x2 unless the round is already ending. */
void hud_showSideMsgFlag2(Task *t)
{
    if (!(g_1d4d918 & 0x10100)) {
        director_createCtrlTask(2, 1, 2);
    }
}
