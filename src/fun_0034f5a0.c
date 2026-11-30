#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* FUN_0034f5a0 0x34F5A0, 64 bytes */
void FUN_0034f5a0(void)
{
    g_9bd9c0 = 0;
    net_loadMessageFile(0x48);
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(net_searchResultConfirmLoop);
}
