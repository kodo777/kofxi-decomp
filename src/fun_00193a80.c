#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* scene_Id30AExit 0x193A80, 64 bytes */
/* desc: Resets systems, releases scene 0x30A and goes to the next scene. */
void scene_Id30AExit(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_Id30ARelease();
    scene_gotoNext(a);
}
