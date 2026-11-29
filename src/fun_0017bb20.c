#include "symbols.h"
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_resetByMode(void);
extern void gfx_setFadeColors(int, int, int);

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
    scene_change(scene_AttractTitleLoop, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
    snd_loadBank(0);
}
