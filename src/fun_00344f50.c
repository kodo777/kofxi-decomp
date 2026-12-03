#include "symbols.h"

extern void net_loadMessageFile(int);
extern void FUN_002099d0(void (*fn)(void));
extern char D_343FF0[];

/* fun_00344f50 0x344F50, 80 bytes */
/* desc: Shows message 44 and starts a 30 frame wait before the netcnf selection screen. */
void net_netcnfSelectInit(void)
{
    net_loadMessageFile(44);
    task_setOrCreate(D_343FF0, 1);
    g_1dfbe90 = 30;
    FUN_002099d0(net_netcnfSelectWait);
}
