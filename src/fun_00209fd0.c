#include "symbols.h"

/* FUN_00209fd0 0x209FD0, 64 bytes */
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void (*fn)(void));
extern void task_setOrCreate(void *, int);
extern char D_344000[];
extern void FUN_0020a010(void);

void FUN_00209fd0(void)
{
    FUN_001a48c0(0x20);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(FUN_0020a010);
}
