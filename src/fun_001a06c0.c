#include "symbols.h"
extern void scene_resetGameState(void);

/* scene_GameOverExitLoop 0x1A06C0, 64 bytes */
/* desc: state installed by scene_GameOverExit that does cleanup calls and hands over to the next-scene dispatcher */
void scene_GameOverExitLoop(int a)
{
    sys_stopStub();
    scene_resetGameState();
    scene_change(scene_dispatchNext, a);
}
