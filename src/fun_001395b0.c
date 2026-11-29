#include "symbols.h"
extern void scene_gotoNext(int);

/* scene_OrderSelectExit 0x1395B0, 112 bytes */
/* desc: releases leader select data, resets systems, then goes to the next scene (or a debug step) */
void scene_OrderSelectExit(int arg)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_LeaderSelectRelease();
    if (g_9ba208 & 0x100000) {
        scene_change(scene_OrderSelectDebugLoop, arg);
    } else {
        scene_gotoNext(arg);
    }
}
