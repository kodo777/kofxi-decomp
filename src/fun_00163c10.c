#include "symbols.h"

extern void scene_gotoNext(int *p);

/* scene_ReturnToTitleExit 0x163C10, 64 bytes */
/* desc: next state: resets the task pool and slots then goes to the next scene */
void scene_ReturnToTitleExit(int *p)
{
    g_9bd9d0 = 0xFF;
    task_initPool();
    slots_releaseAll();
    scene_gotoNext(p);
}
