#include "symbols.h"
extern void FUN_00154800(void);

/* scene_GameOverExitLoop 0x1A06C0, 64 bytes */
/* desc: state installed by scene_GameOverExit that does cleanup calls and hands over to the next-scene dispatcher */
void scene_GameOverExitLoop(int a)
{
    sys_stopStub();
    FUN_00154800();
    scene_change(scene_dispatchNext, a);
}
