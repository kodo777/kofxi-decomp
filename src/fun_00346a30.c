#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* FUN_00346a30 0x346a30, 64 bytes */
void FUN_00346a30(void)
{
    net_loadMessageFile(0x20);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(net_reconnectPromptLoop);
}
