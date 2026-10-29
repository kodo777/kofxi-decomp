#include "symbols.h"

/* scene 5 init (scene_GameOverExit, 96 bytes) */
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_0031e7f0(int, int, int);
extern void FUN_001a06c0(int);

void scene_GameOverExit(int p)
{
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_0031e7f0(0, 0, 0);
    setSceneId(5);
    scene_change(FUN_001a06c0, p);
}
