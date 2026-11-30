#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* net_searchNotFoundInit 0x34F5E0, 64 bytes */
/* desc: Shows message 0x1F when the last page has no entry with the searched id, then waits for a button. */
void net_searchNotFoundInit(void)
{
    g_9bd9c0 = 0;
    net_loadMessageFile(0x1F);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_searchResultConfirmLoop);
}
