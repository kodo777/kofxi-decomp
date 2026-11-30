#include "symbols.h"
void FUN_00343460(void (*fn)(void));

/* FUN_0034abb0 0x34ABB0, 48 bytes */
void FUN_0034abb0(void)
{
    task_setOrCreate(FUN_0034a2a0, 1);
    FUN_00343460(net_recentListSelectLoop);
}
