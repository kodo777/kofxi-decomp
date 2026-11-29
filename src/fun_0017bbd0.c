#include "symbols.h"

/* scene_AttractTitleLoop 0x17BBD0, 208 bytes */
/* desc: Per-frame state of scene_AttractTitle that counts the timer, draws a string late in the scene and switches to the exit
 * state. */
void scene_AttractTitleLoop(int a)
{
    if (!((unsigned int)g_9ba228 <= 0x5AAU)) {
        gfx_setStringColor(-1);
        gfx_drawString(268.0f, 416.0f, 15.5f, 512.0f, s_366230, g_9bd538, 0, 1, -1, 0);
    }
    if ((signed char)g_9bb578 != 0) {
        g_9ba228 = g_9ba228 + 1;
    }
    if ((signed char)g_9ba220 != 0) {
        scene_change(scene_AttractTitleExit, a);
        side_hideEntryPrompts();
    }
}
