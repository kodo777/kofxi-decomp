#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern char D_343FF0[];
extern void FUN_003445c0(void);
extern void FUN_00344840(void);

void FUN_00345790(void)
{
    FUN_001a48c0(g_1dfbe90);
    task_setOrCreate(D_343FF0, 1);
    FUN_00156350((int)FUN_003445c0, (SceneFn)FUN_00344840);
}
