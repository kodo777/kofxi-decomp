#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* FUN_00193a80 0x193A80, 64 bytes */
void FUN_00193a80(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    scene_Id30ARelease();
    scene_gotoNext(a);
}
