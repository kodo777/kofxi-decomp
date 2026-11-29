#include "symbols.h"

extern signed char g_1dcf2a0;
extern short g_1dcf2a8;
extern char s_4044b8[];

/* scene_HowTo 0x329840, 144 bytes */
/* desc: Scene entry that creates the HowToDirector task and queues character select as the next scene. */
void scene_HowTo(int p)
{
    side_flushPending();
    sys_resetForScene();
    task_initPool();
    slots_releaseAll();
    g_1dcf2a8 = 0;
    g_1dcf2a0 = 0;
    task_create(scene_HowToDirectorTask, s_4044b8, 9, 4, 0);
    scene_setNext(scene_CharaSelect);
    scene_change(scene_HowToLoop, p);
}
