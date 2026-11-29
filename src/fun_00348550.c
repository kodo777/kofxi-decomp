#include "symbols.h"
extern void FUN_003433f0(void);
extern void FUN_00348590(int);

/* FUN_00348550 0x348550, 64 bytes */
void FUN_00348550(void)
{
    task_setOrCreate(FUN_003433f0, 0);
    scene_setCurrentAndNext((int)FUN_00209ab0, FUN_00348590);
}
