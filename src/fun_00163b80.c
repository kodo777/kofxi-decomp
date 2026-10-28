#include "symbols.h"

/* scene 2 init (FUN_00163b80, 80 bytes) */
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_0017bb20(int);
extern void FUN_00163bd0(int);

void FUN_00163b80(int p)
{
    FUN_00155a10();
    FUN_0014d1f0();
    setSceneId(2);
    scene_setNext(FUN_0017bb20);
    scene_change(FUN_00163bd0, p);
}
