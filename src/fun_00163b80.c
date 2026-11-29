#include "symbols.h"

/* scene 2 init (scene_ReturnToTitle, 80 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);

void scene_ReturnToTitle(int p)
{
    task_initPool();
    slots_releaseAll();
    setSceneId(2);
    scene_setNext(scene_AttractTitle);
    scene_change(scene_ReturnToTitleResetSides, p);
}
