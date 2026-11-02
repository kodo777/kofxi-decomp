#include "symbols.h"

extern void fx_initAll8(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_setReady(void);
extern void gfx_setFadeColors(int, int, int);
extern void FUN_0019d740(int);
extern void result_resetState(void);
extern void result_createTask(int, int);
extern void result_clearFlag(void);
extern void FUN_0017b0e0(int);

/* scene_Id307_A 0x17B040, 160 bytes */
void scene_Id307_A(int p)
{
    fx_initAll8();
    task_initPool();
    slots_releaseAll();
    side_setReady();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(0x307);
    scene_setNext(FUN_0019d740);
    result_resetState();
    result_createTask(p, 6);
    result_clearFlag();
    scene_change(FUN_0017b0e0, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
}
