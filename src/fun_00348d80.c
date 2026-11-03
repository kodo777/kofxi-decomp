#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_003433f0(void);
extern void FUN_00348bb0(void);
extern void FUN_00348df0(void);
extern void FUN_001a4910(void);

/* fun_00348d80 0x348D80, 112 bytes */
void FUN_00348d80(void)
{
    FUN_001a4610(0);
    FUN_001a4910();
    g_9bd9c0 = 0;
    g_gameMode = 12;
    task_setOrCreate(FUN_003433f0, 0);
    task_setOrCreate(FUN_00348bb0, 1);
    g_1dfbe90 = 0;
    FUN_00343460(FUN_00348df0);
}
