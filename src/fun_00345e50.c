#include "symbols.h"
extern void FUN_002215d8(int, void *, int, int);
extern void FUN_00221af0(int, int);
extern void FUN_00224ae8(int, int);

extern int FUN_00345df0();
extern void FUN_00345d70();
extern void FUN_00345db0();
extern char g_1ddeb00[];
extern int g_3d41d0;
extern int g_3d41cc;

/* net_connectStartLoop 0x345E50, 288 bytes */
/* desc: checks the status of the network object at g_3d40a8, issues the next set-up or connect request for that status and waits
 * for it to change */
void net_connectStartLoop(void)
{
    int r = FUN_00345df0();

    switch (r) {
    case 0:
    case 8:
    case 7:
        sys_swapIopModules();
        FUN_00221af0(g_3d40a8, 3600);
        FUN_00224ae8(g_3d40a8, 0);
        FUN_00345d70(FUN_00345df0, r, 3600, 0);
        break;
    case 1:
    case 6:
        FUN_002215d8(g_3d40a8, g_1ddeb00, g_3d41d0, g_3d41cc);
        FUN_00345db0(FUN_00345df0, r, 3600, 0, (unsigned long)net_connectWaitLoop);
        break;
    case -1:
        net_abortSession(0);
        break;
    }
}
