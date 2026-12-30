#include "symbols.h"

/* hud_sideMessageTask 0x1918C0, 592 bytes */
/* desc: Per-side task that tests the side's event flag bits and starts the matching director controls. */
void hud_sideMessageTask(Task *t)
{
    HudCtrlWork *w = t->work;

    if (g_sides[w->side].flags0c & 0x20) hud_showSideMsgFlag20(w->side);
    if (g_sides[w->side].flags0c & 0x80) hud_showSideMsgFlag80(w->side);
    if (g_sides[w->side].flags0c & 0x100) hud_showSideMsgFlag100(w->side);
    if (g_sides[w->side].flags0c & 0x4) hud_showSideMsgFlag4(w->side);
    if (g_sides[w->side].flags0c & 0x10) hud_showSideMsgFlag10(t);
    if (g_sides[w->side].flags0c & 0x8) hud_showSideMsgFlag8(t);
    if (g_sides[w->side].flags0c & 0x1) hud_showSideMsgFlag1(t);
    if (g_sides[w->side].flags0c & 0x2) hud_showSideMsgFlag2(t);
    if (g_sides[w->side].flags0c & 0x40) hud_showSideMsgFlag40(t);
}
