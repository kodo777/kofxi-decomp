#include "symbols.h"

/* scene 0x100 init (scene_AttractTitle, 176 bytes) */
extern void fx_initAll8(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);
extern void result_resetState(void);
extern void result_createTask(int, int);
extern void result_clearFlag(void);
extern void FUN_0014bc30(int);
extern void scene_TitleToDemo(int);
extern void FUN_0017bbd0(int);

void scene_AttractTitle(int p)
{
    fx_initAll8();
    task_initPool();
    slots_releaseAll();
    side_resetByMode();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x100);
    scene_setNext(scene_TitleToDemo);
    result_resetState();
    result_createTask(p, 0);
    result_clearFlag();
    scene_change(FUN_0017bbd0, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
    FUN_0014bc30(0);
}
