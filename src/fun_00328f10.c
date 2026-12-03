#include "symbols.h"

void scene_resetSystems(void);
void scene_gotoNext(int a);

/* scene_GameOverReleaseExit 0x328F10, 64 bytes */
/* desc: State installed by scene_GameOverLoop that resets systems, releases GameOver and goes to the next scene. */
void scene_GameOverReleaseExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_GameOverRelease();
    scene_gotoNext(a);
}
