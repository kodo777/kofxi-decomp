#include "symbols.h"

extern int g_1dfbe88;
extern void FUN_00343460(void (*fn)(void));
extern void net_listEditLoop(void);

/* FUN_003499d0 0x3499D0, 96 bytes */
void FUN_003499d0(void)
{
    if (g_1dfbe88 == 1) {
        task_setOrCreate(func_003493B0, 1);
    } else {
        task_setOrCreate(FUN_00349680, 1);
    }
    FUN_00343460(net_listEditLoop);
}
