#include "symbols.h"

/* scene 0x200 init (scene_Id200, 160 bytes) */
extern void FUN_001717d0(void);
extern void task_initPool(void);
extern void FUN_001a0c00(void);
extern void gfx_setBgColors(int, int, int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void scene_ReturnToTitle(int);
extern void FUN_0017b580(int);

void scene_Id200(int p)
{
    task_initPool();
    FUN_001717d0();
    gfx_setBgColors(0, 0, 0);
    setSceneId(0x200);
    scene_setNext(scene_ReturnToTitle);
    FUN_001a0c00();
    FUN_001762f0();
    FUN_001768a0(p, 8);
    FUN_00178450();
    scene_change(FUN_0017b580, p);
    g_9bb690 = 0;
    g_9bb578 = 0;
}
