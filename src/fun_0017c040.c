#include "symbols.h"

extern unsigned short g_9bda88;
extern void scene_gotoNext(int a);

/* scene_NameEntryExit 0x17C040, 96 bytes */
/* desc: Last state of scene_NameEntry: resets tasks and slots and goes to the next scene. */
void scene_NameEntryExit(int a)
{
    g_9bd9d0 = 0xFF;
    task_initPool();
    slots_releaseAll();
    g_9bda88 &= 0xFFFC;
    scene_gotoNext(a);
}
