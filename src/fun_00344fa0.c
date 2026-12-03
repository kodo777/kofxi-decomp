#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));

/* net_netcnfSelectWait 0x344FA0, 128 bytes */
/* desc: Waits out the countdown, creates the names task and proceeds to set up netcnf selection. */
void net_netcnfSelectWait(void)
{
    volatile unsigned short *t = (volatile unsigned short *)&g_1dfbe90;
    *t -= 1;
    if (*t == 0) {
        *(unsigned short *)g_3d4050 = 0xFFFF;
        *(unsigned short *)g_3d4058 = 0xFFFF;
        task_setOrCreate(net_netcnfNamesTask, 1);
        FUN_002099d0(net_netcnfSelectSetup);
        net_netcnfSelectSetup();
    }
}
