#include "symbols.h"
extern void FUN_001548d0(void);

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* FUN_00130130 0x130130, 80 bytes */
void FUN_00130130(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_AttractRankingRelease();
    FUN_001548d0();
    scene_gotoNext(a);
}
