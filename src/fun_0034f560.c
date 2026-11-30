#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_searchFoundInit 0x34F560, 64 bytes */
/* desc: Shows message 0x1E when the searched id is found in the list, then waits for a button. */
void net_searchFoundInit(void)
{
    g_9bd9c0 = 0;
    net_loadMessageFile(0x1E);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_searchResultConfirmLoop);
}
