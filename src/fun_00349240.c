#include "symbols.h"

extern int g_1dfbe88;
extern void FUN_00343460(void (*fn)(void));

/* FUN_00349240 0x349240, 64 bytes */
void FUN_00349240(void)
{
    g_1de4378 = g_1dfbe88;
    task_setOrCreate(net_listMenuDraw, 1);
    FUN_00343460(net_listMenuLoop);
}
