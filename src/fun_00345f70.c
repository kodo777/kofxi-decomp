#include "symbols.h"
extern void FUN_00221660(int);

extern int net_getIfState();
extern void net_awaitStatusChange();
extern void FUN_002099d0(void *);

/* net_connectWaitLoop 0x345F70, 208 bytes */
/* desc: follows the connect request status, retrying or waiting as needed, moving on when it reports 4 and aborting on failure */
void net_connectWaitLoop(void)
{
    int r = net_getIfState();

    switch (r) {
    case 1:
    case 6:
    case 7:
        net_abortSession(0);
        break;
    case 2:
        FUN_00221660(g_3d40a8);
        net_awaitStatusChange(net_getIfState, r, 3600, 0);
        break;
    case 3:
        net_awaitStatusChange(net_getIfState, r, 3600, 0);
        break;
    case 4:
        FUN_002099d0(net_loadConfigChainInit);
        break;
    case 0:
    case 5:
        break;
    case -1:
        net_abortSession(0);
        break;
    }
}
