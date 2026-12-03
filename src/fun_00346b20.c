#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* net_reconnectQuitConfirmInit 0x346b20, 80 bytes */
/* desc: Opens the quit Yes/No confirmation from the reconnect prompt. */
void net_reconnectQuitConfirmInit(void)
{
    g_1de4378 = 1;
    net_loadMessageFile(0x19);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_reconnectQuitConfirmLoop);
}
