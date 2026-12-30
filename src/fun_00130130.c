#include "symbols.h"
extern void scene_resetAttractState(void);

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* scene_AttractRankingExit 0x130130, 80 bytes */
/* desc: Resets systems, releases the attract ranking scene, resets game state and goes to the next scene. */
void scene_AttractRankingExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_AttractRankingRelease();
    scene_resetAttractState();
    scene_gotoNext(a);
}
