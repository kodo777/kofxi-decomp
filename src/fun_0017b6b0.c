#include "symbols.h"

/* scene 0x201 init (scene_TitleMenu, 192 bytes) */
extern void FUN_001717d0(void);
extern void task_initPool(void);
extern void FUN_001a0c00(void);
extern void gfx_setBgColors(int, int, int);
extern void FUN_001762f0(void);
extern void FUN_001768a0(int, int);
extern void FUN_00178450(void);
extern void FUN_0032d220(void);
extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void scene_ReturnToTitle(int);
extern void FUN_0017b770(int);

void scene_TitleMenu(int p)
{
    task_initPool();
    FUN_001717d0();
    FUN_0032d220();
    FUN_001a4b00();
    FUN_0032c7d0();
    gfx_setBgColors(0, 0, 0);
    g_gameMode = GM_ARCADE;
    g_9bdad8 = 0;
    setSceneId(0x201);
    scene_setNext(scene_ReturnToTitle);
    FUN_001a0c00();
    g_9bb690 = 0;
    FUN_001762f0();
    FUN_001768a0(p, 9);
    FUN_00178450();
    scene_change(FUN_0017b770, p);
    g_9bb578 = 0;
}
