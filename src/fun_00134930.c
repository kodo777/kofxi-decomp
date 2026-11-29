#include "symbols.h"

extern char g_4158b8;

/* scene_LeaderSelectLoop 0x134930, 64 bytes */
/* desc: handler set by the leader select scenes; waits for the done flag */
void scene_LeaderSelectLoop(int a)
{
    if (g_4158b8) {
        scene_change(scene_LeaderSelectExit, a);
    }
}

/* desc: changes on from the leader select loop to the next scene handler */
void scene_LeaderSelectExit(int a)
{
    scene_change(scene_OrderSelect, a);
}
