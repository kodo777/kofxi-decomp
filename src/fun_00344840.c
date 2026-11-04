#include "symbols.h"

extern void FUN_00300f30(void);
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void *);
extern void task_setOrCreate(void *, int);
extern void FUN_003433f0(void);
extern void FUN_003448d0(void);
extern char D_344000[];

void FUN_00344840(void) {
    FUN_00300f30();
    g_9e9738 = 0;
    task_initPool();
    g_1dfbeb0 = 0;
    g_1dfbeb4 = 0;
    g_1dfbeb8 = 0;
    gfx_setFadeColors(0, 0, 0);
    FUN_001a48c0(0x22);
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(FUN_003448d0);
}
