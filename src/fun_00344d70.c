#include "symbols.h"

extern int g_1de42f8;
extern int g_1de42fc;
extern int g_1de4300;
extern int g_1de42e0[];
extern char *g_3d3fc0;
extern char *g_3d4000;
extern char *g_3d4040;
extern int FUN_00129e28(char *a, char *b);
extern void FUN_002099d0(void (*fn)(void));

/* net_netcnfCheckEntries 0x344D70, 480 bytes */
/* desc: Checks that each combination's two referenced settings exist and errors if no combination is complete. */
void net_netcnfCheckEntries(void)
{
    int j;
    int i;

    for (i = 0; i < g_1de42f8; i++) {
        g_1de42e0[i] = 2;
        for (j = 0; j < g_1de42fc; j++) {
            if (!FUN_00129e28(g_3d3fc0 + j * 0x240 + 8, g_3d4040 + i * 0x1340)) break;
        }
        if (j < g_1de42fc)
            g_1de42e0[i]--;
        for (j = 0; j < g_1de4300; j++) {
            if (!FUN_00129e28(g_3d4000 + j * 0x240 + 8, g_3d4040 + i * 0x1340 + 0x100)) break;
        }
        if (j < g_1de4300)
            g_1de42e0[i]--;
    }
    for (i = 0; i < g_1de42f8; i++) {
        if (g_1de42e0[i] == 0) {
            FUN_002099d0(net_netcnfSelectInit);
            return;
        }
    }
    g_1dfbe90 = 0x36;
    scene_setCurrentAndNext((int)net_netcnfDeleteConfirmInit, (SceneFn)net_bootMenuReturnInit);
}
