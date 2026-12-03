#include "symbols.h"
extern void FUN_001a82e0(char *s, int n, char *a, char *b);

extern char s_4050a0[];
extern char *g_3d3f80;
extern char *g_3d4040;

/* fun_00344ca0 0x344CA0, 112 bytes */
/* desc: Requests the contents of the combination entry indexed by the load counter. */
void net_netcnfRequestEntry(void)
{
    FUN_001a82e0(s_4050a0, 0, g_3d3f80 + g_1dfbe90 * 0x240 + 0x108, g_3d4040 + g_1dfbe90 * 0x1340);
    scene_setCurrentAndNext((int)net_netcnfSyncWaitLoop, (SceneFn)net_netcnfNextEntry);
}
