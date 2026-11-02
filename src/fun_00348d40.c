#include "symbols.h"

extern void task_setOrCreate(void (*fn)(void), int a);
extern void FUN_00343460(void (*fn)(void));
extern void FUN_00348bb0(void);
extern void FUN_00348df0(void);

/* FUN_00348d40 0x348D40, 64 bytes */
void FUN_00348d40(void)
{
    task_setOrCreate(FUN_00348bb0, 1);
    g_1dfbe90 = 0;
    g_1de4378 = 0;
    FUN_00343460(FUN_00348df0);
}
