#include "symbols.h"

extern void task_initPool(void);
extern void slots_releaseAll(void);
extern void side_flushPending(void);
extern void gfx_setFadeColors(int, int, int);
extern void FUN_0017c0a0(void);
extern void FUN_0019d740(int);
extern void FUN_0017bfa0(int);

/* scene_NameEntry 0x17BF20, 128 bytes */
void scene_NameEntry(int p)
{
    setSceneId(0x30C);
    side_flushPending();
    task_initPool();
    slots_releaseAll();
    gfx_setFadeColors(0, 0, 0);
    scene_setNext(FUN_0019d740);
    FUN_0017c0a0();
    scene_change(FUN_0017bfa0, p);
}
