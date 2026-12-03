#include "symbols.h"
extern void FUN_0020f5b0(int);
extern void net_awaitStatusChange(void *, int, int, int);
extern void FUN_002099d0(SceneFn);

/* net_closeSessionLoop 0x347010, 176 bytes */
/* desc: closes the current session if it is open and waits until its status shows closed before continuing to the stored next
 * state */
void net_closeSessionLoop(void)
{
    int r = net_getSessionState();
    switch (r) {
    case 1:
        FUN_0020f5b0(g_1ddeab8);
        net_awaitStatusChange((void *)net_getSessionState, r, 6000, 6);
        break;
    case 0:
        FUN_002099d0(g_92f78c);
        break;
    case -2:
        net_abortSession(13);
        break;
    case 2:
    case 3:
    case 4:
        break;
    case -1:
    case 5:
        net_abortSession(15);
        break;
    }
}
