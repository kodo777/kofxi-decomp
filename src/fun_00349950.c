#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00343460(void (*fn)(void));
extern int g_1dfbe88;
extern void func_003493B0(void);
extern void FUN_00349680(void);
extern void FUN_00349a30(void);

/* FUN_00349950 0x349950 */
void FUN_00349950(void)
{
    g_1de4378 = 0;
    FUN_002099d0(FUN_00349970);
}

/* FUN_00349970 0x349970 */
void FUN_00349970(void)
{
    if (g_1dfbe88 == 1) {
        task_setOrCreate(func_003493B0, 1);
    } else {
        task_setOrCreate(FUN_00349680, 1);
    }
    FUN_00343460(FUN_00349a30);
}
