#include "symbols.h"

/* scene_Id200Loop 0x17B580, 208 bytes */
/* desc: Draws the prompt text in scene_Id200 until a timeout or the demo ends. */
void scene_Id200Loop(int arg)
{
    if ((signed char)g_9bb578 != 0) {
        gfx_setStringColor(-1);
        gfx_drawString(268.0f, 416.0f, 15.5f, 512.0f, s_366230, g_9bd538, 0, 1, -1, 0);
    }
    if (g_9bb690 > 3600 || (signed char)g_9ba220 == 1) {
        scene_change(scene_Id200Exit, arg);
        side_hideEntryPrompts();
    }
    g_9bb690 = g_9bb690 + 1;
}
