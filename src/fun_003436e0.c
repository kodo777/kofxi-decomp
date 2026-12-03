#include "symbols.h"

/* net_startScreenExitSlowFade 0x3436E0, 32 bytes */
/* desc: Starts the exit state that raises the g_9bd9c0 level slowly (0.01 per frame) before the given state. */
void net_startScreenExitSlowFade(SceneFn arg)
{
    g_frameA = 0;
    g_9bd9c0 = 0;
    scene_setCurrentAndNext((int)FUN_00343650, arg);
}
