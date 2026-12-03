#include "symbols.h"
extern int FUN_001a80e8(void);
extern void FUN_001a8108(int *);
extern void FUN_002099d0(SceneFn);
extern int g_1dfbe80;

/* net_netcnfSyncWaitLoop 0x345B20, 464 bytes */
/* desc: Waits for the pending network-config request, stores its result or routes each error code to an error screen. */
void net_netcnfSyncWaitLoop(void)
{
    struct { int v; char pad[780]; } s;
    if (FUN_001a80e8() == 0) {
        FUN_001a8108(&s.v);
        if (s.v < 0) {
            switch (s.v) {
            case -15:
                g_1dfbe90 = 46;
                scene_setCurrentAndNext((int)net_netcnfDeleteConfirmInit, (SceneFn)net_bootMenuReturnInit);
                return;
            case -1:
            case -14:
                g_1dfbe90 = 48;
                scene_setCurrentAndNext((int)net_netcnfDeleteConfirmInit, (SceneFn)net_bootMenuReturnInit);
                return;
            case -100:
                g_1dfbe90 = 36;
                scene_setCurrentAndNext((int)net_netcnfCardErrorInit, (SceneFn)net_bootMenuReturnInit);
                return;
            case -21:
                g_1dfbe80 = 0;
                FUN_002099d0(g_92f78c);
                return;
            case -9:
            case -10:
            case -11:
                g_1dfbe90 = 55;
                scene_setCurrentAndNext((int)net_netcnfCardErrorInit, (SceneFn)net_bootMenuReturnInit);
                return;
            case -8:
                g_1dfbe90 = 55;
                scene_setCurrentAndNext((int)net_netcnfCardErrorInit, (SceneFn)net_bootMenuReturnInit);
                return;
            default:
                g_1dfbe90 = 53;
                scene_setCurrentAndNext((int)net_netcnfCardErrorInit, (SceneFn)net_bootMenuReturnInit);
                return;
            }
        } else {
            g_1dfbe80 = s.v;
            FUN_002099d0(g_92f78c);
        }
    }
}
