#include "symbols.h"
extern void FUN_001a8250(char *s, int n, int a, int b);

extern int g_1dfbe80;
extern int g_1de42f8[3];
extern int g_3d3f80;
extern char s_4050a0[];

/* net_netcnfRequestNetList 0x344AD0, 256 bytes */
/* desc: Stores the type 2 count, errors if there are no entries, clamps the counts and requests the type 0 list. */
void net_netcnfRequestNetList(void)
{
    g_1de42f8[2] = g_1dfbe80;
    if (g_1dfbe80 + (g_1de42f8[0] + g_1de42f8[1]) == 0) {
        g_1dfbe90 = 0x24;
        scene_setCurrentAndNext((int)net_netcnfCardErrorInit, (SceneFn)net_bootMenuReturnInit);
        return;
    }
    if (g_1de42f8[0] > 6) {
        g_1de42f8[0] = 6;
    }
    if (g_1de42f8[1] > 4) {
        g_1de42f8[1] = 4;
    }
    if (g_1de42f8[2] > 4) {
        g_1de42f8[2] = 4;
    }
    FUN_001a8250(s_4050a0, 0, g_3d3f80, g_1de42f8[0]);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfRequestIfcList);
}
