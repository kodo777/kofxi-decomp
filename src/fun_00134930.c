#include "symbols.h"

extern char g_4158b8;

/* scene_LeaderSelectLoop 0x134930, 64 bytes */
void scene_LeaderSelectLoop(int a)
{
    if (g_4158b8) {
        scene_change(scene_LeaderSelectExit, a);
    }
}

void scene_LeaderSelectExit(int a)
{
    scene_change(scene_OrderSelect, a);
}
