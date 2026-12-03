#include "symbols.h"
extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

void FUN_003469c0(void)
{
    if (net_isLinkLost() != 0) {
        FUN_002099d0(FUN_00346930);
    } else {
        net_loadMessageFile(0x20);
        task_setOrCreate(D_344000, 1);
        g_1de4378 = 0;
        FUN_002099d0(net_reconnectPromptLoop);
    }
}
