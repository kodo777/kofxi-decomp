#include "symbols.h"

void scene_resetSystems(void);
void scene_gotoNext(int a);

/* FUN_00328f10 0x328F10, 64 bytes */
void FUN_00328f10(int a)
{
    g_9bd9d0 = 0xFF;
    scene_resetSystems();
    FUN_003291a0();
    scene_gotoNext(a);
}
