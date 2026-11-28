#include "symbols.h"
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void (*fn)(void));
extern void task_setOrCreate(void *, int);
extern char D_344000[];

void FUN_003469c0(void)
{
    if (FUN_00343180() != 0) {
        FUN_002099d0(FUN_00346930);
    } else {
        FUN_001a48c0(0x20);
        task_setOrCreate(D_344000, 1);
        g_1de4378 = 0;
        FUN_002099d0(FUN_00346a70);
    }
}
