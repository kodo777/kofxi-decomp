#include "symbols.h"
extern void scene_gotoNext(int);

/* scene_OrderSelectExit 0x1395B0, 112 bytes */
void scene_OrderSelectExit(int arg)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    menu_leaderSelectRelease();
    if (g_9ba208 & 0x100000) {
        scene_change(scene_debugPreGameLoop, arg);
    } else {
        scene_gotoNext(arg);
    }
}
