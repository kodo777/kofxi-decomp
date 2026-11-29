#include "symbols.h"

extern void scene_resetSystems(void);
extern void scene_gotoNext(int a);

/* FUN_00170c70 0x170C70, 64 bytes */
void FUN_00170c70(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    FUN_00171790();
    scene_gotoNext(a);
}
