#include "symbols.h"

/* scene 0x100 init (scene_AttractTitle, 176 bytes) */
extern void FUN_001717d0(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_001a0c00(void);
extern void gfx_setBgColors(int, int, int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void FUN_0014bc30(int);
extern void scene_TitleToDemo(int);
extern void FUN_0017bbd0(int);

void scene_AttractTitle(int p)
{
    FUN_001717d0();
    task_initPool();
    slots_releaseAll();
    FUN_001a0c00();
    gfx_setBgColors(0, 0, 0);
    setSceneId(0x100);
    scene_setNext(scene_TitleToDemo);
    FUN_001762f0();
    FUN_001768a0(p, 0);
    FUN_00178450();
    scene_change(FUN_0017bbd0, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
    FUN_0014bc30(0);
}
