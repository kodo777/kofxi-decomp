#include "symbols.h"
extern void FUN_00224050(void *a);

extern char g_1de00e0[], g_1de1158[], g_1de21d0[], g_1de3248[];
extern void FUN_00221740(int a);
extern void FUN_002099d0(void (*fn)(void));

/* net_shutdownTask 0x346490, 176 bytes (two functions: 0x346490 and 0x3464b0) */
/* desc: Entry state of the network shutdown sequence, going through FUN_0020a1d0. */
void net_shutdownTask(void)
{
    scene_setCurrentAndNext((int)FUN_0020a1d0, (SceneFn)FUN_003464b0);
}

void FUN_003464b0(void)
{
    int r;
    FUN_00224050(g_1de00e0);
    FUN_00224050(g_1de1158);
    FUN_00224050(g_1de21d0);
    FUN_00224050(g_1de3248);
    r = FUN_00221a58(g_3d40a8);
    if ((unsigned)(r - 7) < 2) {
        FUN_002099d0(net_shutdownExit);
    } else {
        FUN_00221740(g_3d40a8);
        FUN_002099d0(net_shutdownWaitUpLoop);
    }
}
