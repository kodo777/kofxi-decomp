#include "symbols.h"

extern void scene_gotoNext(int *p);

/* FUN_00163c10 0x163C10, 64 bytes */
void FUN_00163c10(int *p)
{
    g_9bd9d0 = 0xFF;
    task_initPool();
    slots_releaseAll();
    scene_gotoNext(p);
}
