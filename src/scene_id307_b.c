#include "symbols.h"

extern void FUN_001717d0(void);
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void FUN_001a0c00(void);
extern void gfx_setBgColors(int, int, int);
extern void FUN_0019d740(int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void FUN_0017b330(int);

/* scene_Id307_B 0x17B290, 160 bytes */
void scene_Id307_B(int p)
{
    FUN_001717d0();
    task_initPool();
    slots_releaseAll();
    FUN_001a0c00();
    gfx_setBgColors(0, 0, 0);
    setSceneId(0x307);
    scene_setNext(FUN_0019d740);
    FUN_001762f0();
    FUN_001768a0(p, 5);
    FUN_00178450();
    scene_change(FUN_0017b330, p);
    g_9ba228 = 0;
}
