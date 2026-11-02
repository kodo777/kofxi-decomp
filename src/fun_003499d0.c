#include "symbols.h"

extern int g_1dfbe88;
extern void task_setOrCreate(void (*fn)(void), int a);
extern void FUN_00343460(void (*fn)(void));
extern void func_003493B0(void);
extern void FUN_00349680(void);
extern void FUN_00349ba0(void);

/* FUN_003499d0 0x3499D0, 96 bytes */
void FUN_003499d0(void)
{
    if (g_1dfbe88 == 1) {
        task_setOrCreate(func_003493B0, 1);
    } else {
        task_setOrCreate(FUN_00349680, 1);
    }
    FUN_00343460(FUN_00349ba0);
}
