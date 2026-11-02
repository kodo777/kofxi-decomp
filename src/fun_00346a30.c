#include "symbols.h"

extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];
extern void FUN_00346a70(void);

/* FUN_00346a30 0x346a30, 64 bytes */
void FUN_00346a30(void)
{
    FUN_001a48c0(0x20);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(FUN_00346a70);
}
