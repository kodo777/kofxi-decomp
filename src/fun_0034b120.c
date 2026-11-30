#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_344000[];

/* net_categoryQuitConfirmInit 0x34B120, 80 bytes */
/* desc: Loads message 70, creates the dialog task and installs net_categoryQuitConfirmLoop. */
void net_categoryQuitConfirmInit(void)
{
    g_1de4378 = 1;
    net_loadMessageFile(70);
    task_setOrCreate(D_344000, 1);
    FUN_002099d0(net_categoryQuitConfirmLoop);
}
