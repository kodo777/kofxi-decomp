#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_003433f0(void);
extern void FUN_00209ab0(void);
extern void FUN_00348590(int);

/* FUN_00348550 0x348550, 64 bytes */
void FUN_00348550(void)
{
    task_setOrCreate(FUN_003433f0, 0);
    FUN_00156350((int)FUN_00209ab0, FUN_00348590);
}
