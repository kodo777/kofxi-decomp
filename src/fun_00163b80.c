#include "symbols.h"

/* scene 2 init (scene_Id02, 80 bytes) */
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void scene_AttractIntro(int);
extern void FUN_00163bd0(int);

void scene_Id02(int p)
{
    FUN_00155a10();
    FUN_0014d1f0();
    setSceneId(2);
    scene_setNext(scene_AttractIntro);
    scene_change(FUN_00163bd0, p);
}
