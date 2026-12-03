#include "symbols.h"

extern int g_1dfbe88;
extern void net_startScreenEnter(void (*fn)(void));

/* FUN_00349240 0x349240, 64 bytes */
void FUN_00349240(void)
{
    g_1de4378 = g_1dfbe88;
    task_setOrCreate(net_listMenuDraw, 1);
    net_startScreenEnter(net_listMenuLoop);
}
