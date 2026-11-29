#include "symbols.h"
extern void side_hideEntryPrompts(void);
extern signed char g_9ba218;

/* fun_00329760 0x329760, 112 bytes */
void FUN_00329760(int arg0)
{
    if (*(signed char *)&g_9ba220 != 0) {
        g_9ba218 = 0;
        scene_change(FUN_003297d0, arg0);
        side_hideEntryPrompts();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228 += 1;
    }
}
