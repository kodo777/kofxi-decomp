#include "symbols.h"

extern void scene_resetSystems(void);

/* scene_WinQuoteExit 0x15DBF0, 64 bytes */
/* desc: Exit state installed by scene_WinQuoteLoop: resets systems, releases the scene resources and goes to the next scene. */
void scene_WinQuoteExit(int *p)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_WinQuoteRelease();
    scene_gotoNext(p);
}
