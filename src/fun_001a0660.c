#include "symbols.h"

/* scene 5 init (scene_GameOverExit, 96 bytes) */
extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void gfx_setFadeColors(int, int, int);

void scene_GameOverExit(int p)
{
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    setSceneId(5);
    scene_change(scene_GameOverExitLoop, p);
}
