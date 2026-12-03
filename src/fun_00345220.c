#include "symbols.h"

extern char *g_3d3f80, *g_3d3fc0, *g_3d4000, *g_3d4040;
extern unsigned short *g_3d4048;
extern int g_1de42fc, g_1de4300;
int FUN_00129e28(char *a, char *b);
void FUN_0020d730(unsigned short *dst, char *src);
void FUN_0020d950(unsigned short *dst, char *src);
void FUN_002099d0(void *);

/* net_netcnfSelectRefresh 0x345220, 512 bytes */
/* desc: Rebuilds the names for the current netcnf entry and goes straight back to net_netcnfSelectLoop. */
void net_netcnfSelectRefresh(void)
{
    int i;
    int j;

    FUN_0020d730(g_3d4048, g_3d3f80 + g_1de4378 * 0x240 + 0x108);
    net_truncateNetcnfName(g_3d4048);
    for (i = 0; i < g_1de42fc; i++) {
        if (!FUN_00129e28(g_3d3fc0 + i * 0x240 + 8, g_3d4040 + g_1de4378 * 0x1340)) break;
    }
    if (i < g_1de42fc) {
        FUN_0020d950((unsigned short *)g_3d4050, g_3d3fc0 + i * 0x240 + 0x108);
        net_truncateNetcnfName((unsigned short *)g_3d4050);
    } else {
        *(unsigned short *)g_3d4050 = 0xffff;
    }
    for (i = 0; i < g_1de4300; i++) {
        if (!FUN_00129e28(g_3d4000 + i * 0x240 + 8, g_3d4040 + g_1de4378 * 0x1340 + 0x100)) break;
    }
    if (i < g_1de4300) {
        FUN_0020d730((unsigned short *)g_3d4058, g_3d4000 + i * 0x240 + 0x108);
        net_truncateNetcnfName((unsigned short *)g_3d4058);
    } else {
        *(unsigned short *)g_3d4058 = 0xffff;
    }
    FUN_002099d0(net_netcnfSelectLoop);
    net_netcnfSelectLoop();
}
