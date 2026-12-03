#include "symbols.h"
extern void hud_showSideMsgFlag10(void *t);
extern void hud_showSideMsgFlag8(void *t);
extern void hud_showSideMsgFlag1(void *t);
extern void hud_showSideMsgFlag2(void *t);
extern void hud_showSideMsgFlag40(void *t);

/* hud_sideMessageTask 0x1918C0, 592 bytes */
/* desc: Per-side task that tests the side's event flag bits and starts the matching director controls. */
void hud_sideMessageTask(void *t)
{
    unsigned char *p = *(unsigned char **)((char *)t + 0x10);

    if (g_sides[*p].flags0c & 0x20) hud_showSideMsgFlag20(*p);
    if (g_sides[*p].flags0c & 0x80) hud_showSideMsgFlag80(*p);
    if (g_sides[*p].flags0c & 0x100) hud_showSideMsgFlag100(*p);
    if (g_sides[*p].flags0c & 0x4) hud_showSideMsgFlag4(*p);
    if (g_sides[*p].flags0c & 0x10) hud_showSideMsgFlag10(t);
    if (g_sides[*p].flags0c & 0x8) hud_showSideMsgFlag8(t);
    if (g_sides[*p].flags0c & 0x1) hud_showSideMsgFlag1(t);
    if (g_sides[*p].flags0c & 0x2) hud_showSideMsgFlag2(t);
    if (g_sides[*p].flags0c & 0x40) hud_showSideMsgFlag40(t);
}
