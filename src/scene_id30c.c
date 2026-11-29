#include "symbols.h"

extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void gfx_setFadeColors(int, int, int);

/* scene_NameEntry 0x17BF20, 128 bytes */
void scene_NameEntry(int p)
{
    setSceneId(0x30C);
    side_flushPending();
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    scene_setNext(scene_dispatchNext);
    scene_NameEntryInit();
    scene_change(scene_NameEntryLoop, p);
}
