#include "symbols.h"
extern void FUN_00225ef8(int);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00209ab0 0x209AB0, 80 bytes */
void FUN_00209ab0(void)
{
    FUN_00225ef8(0);
    net_loadKddiMessageData(0);
    task_setOrCreate(FUN_00209830, 1);
    g_1dfbe90 = 4;
    FUN_002099d0(FUN_00209b00);
}
