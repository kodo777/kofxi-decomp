#include "symbols.h"
extern void FUN_00273d78(void);
extern int FUN_00273a80(void);
extern void FUN_002099d0(void *);
extern short g_1dfbe92;

/* net_authErrorInit 0x312630, 176 bytes */
/* desc: Loads the error screen, creates its display task and shuts down the library before the delay state. */
void net_authErrorInit(void)
{
    net_resetLinkCheck();
    net_loadDnasMessageData(g_1dfbe90);
    if (g_1dfbe90 != 0) {
        task_setOrCreate(net_authErrorScreenTask, 1);
    } else {
        task_setOrCreate(net_authScreenTask, 1);
    }
    if (FUN_00273a80() == -3) {
        FUN_00273d78();
        FUN_002099d0(net_authErrorShutdownWait);
        return;
    }
    g_1dfbe92 = 30;
    FUN_002099d0(net_authErrorDelayLoop);
}
