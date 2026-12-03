#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern void D_344000(void);
extern void *g_1dfbe80;
extern void *g_1dfbe84;

/* fun_003457e0 0x3457E0, 112 bytes */
/* desc: Shows a confirmation message with yes and no callbacks, the no path being net_netcnfDeleteCancelInit. */
void net_netcnfDeleteConfirmInit(void)
{
    net_loadMessageFile(g_1dfbe90);
    task_setOrCreate(D_344000, 1);
    g_1de4378 = 1;
    g_1dfbe80 = D_345970;
    g_1dfbe84 = net_netcnfDeleteCancelInit;
    FUN_002099d0(D_345850);
}
