#include "symbols.h"

extern void FUN_001717d0(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_001a0cc0(void);
extern void gfx_setBgColors(int, int, int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void FUN_0017b920(int);

/* scene_Id307_C 0x17B890, 144 bytes */
void scene_Id307_C(int p)
{
    FUN_001717d0();
    task_initPool();
    slots_releaseAll();
    FUN_001a0cc0();
    gfx_setBgColors(0, 0, 0);
    setSceneId(0x307);
    FUN_001762f0();
    FUN_001768a0(p, 7);
    FUN_00178450();
    scene_change(FUN_0017b920, p);
    g_9ba220 = 0;
    g_9ba228 = 0;
}
