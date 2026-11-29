#include "symbols.h"
extern void side_hideEntryPrompts(void);
extern signed char g_9ba218;

/* fun_00329760 0x329760, 112 bytes */
/* desc: Per-frame state of scene_TitleToDemo that waits for the done flag, hides the entry prompts and switches to the exit. */
void scene_TitleToDemoLoop(int arg0)
{
    if (*(signed char *)&g_9ba220 != 0) {
        g_9ba218 = 0;
        scene_change(scene_TitleToDemoExit, arg0);
        side_hideEntryPrompts();
    }
    if (*(signed char *)&g_9bb578 != 0) {
        g_9ba228 += 1;
    }
}
