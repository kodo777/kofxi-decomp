#include "symbols.h"
extern void FUN_00343460(void (*fn)(void));

/* FUN_00349200 0x349200, 64 bytes */
void FUN_00349200(void)
{
    g_1de4378 = 0;
    task_setOrCreate(FUN_003491b0, 1);
    FUN_00343460(net_listMenuLoop);
}
