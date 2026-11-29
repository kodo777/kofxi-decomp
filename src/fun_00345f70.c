#include "symbols.h"
extern void FUN_00221660(int);

extern int FUN_00345df0();
extern void FUN_00345d70();
extern void FUN_002099d0(void *);

/* net_connectWaitLoop 0x345F70, 208 bytes */
/* desc: follows the connect request status, retrying or waiting as needed, moving on when it reports 4 and aborting on failure */
void net_connectWaitLoop(void)
{
    int r = FUN_00345df0();

    switch (r) {
    case 1:
    case 6:
    case 7:
        net_abortSession(0);
        break;
    case 2:
        FUN_00221660(g_3d40a8);
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 3:
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 4:
        FUN_002099d0(FUN_00346100);
        break;
    case 0:
    case 5:
        break;
    case -1:
        net_abortSession(0);
        break;
    }
}
