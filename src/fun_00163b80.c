#include "symbols.h"

/* scene 2 init (scene_ReturnToTitle, 80 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void scene_AttractTitle(int);
extern void FUN_00163bd0(int);

void scene_ReturnToTitle(int p)
{
    task_initPool();
    slots_releaseAll();
    setSceneId(2);
    scene_setNext(scene_AttractTitle);
    scene_change(FUN_00163bd0, p);
}
