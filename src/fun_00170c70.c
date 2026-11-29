#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* scene_CntDemoBExit 0x170C70, 64 bytes */
/* desc: Resets systems, releases CntDemoB and goes to the next scene. */
void scene_CntDemoBExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_CntDemoBRelease();
    scene_gotoNext(a);
}
