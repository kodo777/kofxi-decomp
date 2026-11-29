#include "symbols.h"

extern void scene_gotoNext(int *p);

/* scene_titleReturnRelease 0x163C10, 64 bytes */
void scene_titleReturnRelease(int *p)
{
    g_9bd9d0 = 0xFF;
    task_initPool();
    slots_releaseAll();
    scene_gotoNext(p);
}
