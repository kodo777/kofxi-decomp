#include "symbols.h"

/* scene 6 init (scene_Id06, 96 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void gfx_setFadeColors(int, int, int);
extern void FUN_0019b790(void);
extern void FUN_001a0760(int);

void scene_Id06(int p)
{
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(6);
    FUN_0019b790();
    scene_change(FUN_001a0760, p);
}
