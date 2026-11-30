#include "symbols.h"
void FUN_00225ef8(int a);
void net_loadMessageFile(int a);
void FUN_002099d0(void *fn);
extern unsigned short g_1dfbe90;
extern short g_1dfbe92;

/* FUN_00209e60 0x209E60, 160 bytes */
void FUN_00209e60(void)
{
    scene_setCurrentAndNext((int)FUN_0020a330, (SceneFn)FUN_00209e80);
}

void FUN_00209e80(int a)
{
    FUN_00225ef8(0);
    if (net_isInterfaceUp() == 0) {
        net_loadMessageFile(59);
        task_setOrCreate(FUN_00209830, 1);
    } else {
        net_loadKddiMessageData(g_1dfbe90);
        task_setOrCreate(FUN_00209840, 1);
    }
    g_1dfbe92 = 30;
    FUN_002099d0(FUN_00209f00);
}
