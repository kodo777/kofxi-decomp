#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* FUN_00329920 0x329920, 64 bytes */
void FUN_00329920(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_HowToRelease();
    scene_gotoNext(a);
}
