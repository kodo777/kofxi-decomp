#include "symbols.h"
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);

/* scene_Id307_G 0x329420, 160 bytes */
void scene_Id307_G(int p)
{
    fx_initAll8();
    task_initPool();
    slots_releaseAll();
    side_resetByMode();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x307);
    scene_setNext(scene_dispatchNext);
    result_resetState();
    result_createTask(p, 3);
    result_clearFlag();
    scene_change(FUN_003294c0, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
}
