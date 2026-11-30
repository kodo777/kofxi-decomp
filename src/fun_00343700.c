#include "symbols.h"

extern int g_1dfbe9c;
extern SceneFn g_1dfbea0;

/* net_setPendingScene 0x343700, 64 bytes */
/* desc: Stores a frame/arg value and a scene function into globals for a later deferred scene switch. */
void net_setPendingScene(int a, SceneFn b)
{
    g_1dfbe9c = a;
    g_1dfbea0 = b;
}

/* desc: Switches to the scene function stored by net_setPendingScene via scene_setCurrentAndNext. */
void net_gotoPendingScene(void)
{
    scene_setCurrentAndNext(g_1dfbe9c, g_1dfbea0);
}
