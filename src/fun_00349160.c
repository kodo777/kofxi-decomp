#include "symbols.h"

/* fun_00349160 0x349160, 80 bytes */
/* desc: Resets the task pool and fade values, then switches to the previously stored scene handler. */
void net_runStoredScene(void)
{
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    scene_setCurrentAndNext(g_1dfbe9c, g_1dfbea0);
}
