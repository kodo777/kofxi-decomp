#include "symbols.h"

/* scene 6 init (FUN_001a0700, 96 bytes) */
extern void FUN_00155a10(void);
extern void FUN_0014d1f0(void);
extern void FUN_0031e7f0(int, int, int);
extern void FUN_0019b790(void);
extern void FUN_001a0760(int);

void FUN_001a0700(int p)
{
    FUN_00155a10();
    FUN_0014d1f0();
    FUN_0031e7f0(0, 0, 0);
    setSceneId(6);
    FUN_0019b790();
    scene_change(FUN_001a0760, p);
}
