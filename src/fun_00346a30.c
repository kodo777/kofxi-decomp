#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* net_reconnectPromptReopen 0x346a30, 64 bytes */
/* desc: Reopens the reconnect prompt after the quit confirmation is declined, without a link check. */
void net_reconnectPromptReopen(void)
{
    net_loadMessageFile(0x20);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 0;
    FUN_002099d0(net_reconnectPromptLoop);
}
