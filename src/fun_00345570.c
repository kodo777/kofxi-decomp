#include "symbols.h"
extern char s_405110[];
extern char g_1ddeb00[];
extern char *g_3d4040;
extern int FUN_00129e28(char *a, char *b);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_002099d0(void (*fn)(void));

/* net_netcnfCheckSelected 0x345570, 288 bytes */
/* desc: Validates the chosen combination, showing an error if a part is missing or unsupported, else copies it and continues. */
void net_netcnfCheckSelected(void)
{
    if (*(unsigned short *)g_3d4050 == 0xffff) {
        g_1dfbe90 = 40;
        scene_setCurrentAndNext((int)net_netcnfErrorInit, (SceneFn)net_netcnfSelectWait);
        return;
    }
    if (*(unsigned short *)g_3d4058 == 0xffff) {
        g_1dfbe90 = 41;
        scene_setCurrentAndNext((int)net_netcnfErrorInit, (SceneFn)net_netcnfSelectWait);
        return;
    }
    if (FUN_00129e28(g_3d4040 + g_1de4378 * 0x1340 + 0xf00, s_405110)) {
        g_1dfbe90 = 42;
        scene_setCurrentAndNext((int)net_netcnfErrorInit, (SceneFn)net_netcnfSelectWait);
        return;
    }
    FUN_00127120(g_1ddeb00, g_3d4040 + g_1de4378 * 0x1340, 0x1340);
    FUN_002099d0(FUN_00345e00);
}
