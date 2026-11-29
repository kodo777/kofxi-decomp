#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* scene_HowToExit 0x329920, 64 bytes */
/* desc: Last state of the how-to scene: resets systems, releases its resources and goes to the next scene. */
void scene_HowToExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_HowToRelease();
    scene_gotoNext(a);
}
