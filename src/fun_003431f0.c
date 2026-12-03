#include "symbols.h"
extern void FUN_0020ed00(int a, int b);
extern void FUN_00224798(void);
extern void FUN_00225ef8(int a);
extern void FUN_002eb928(int a, int b, void *c, long d);

extern int g_9e9598;
extern int g_9e9590;
extern char g_1ddfe80[];
extern char g_1de00e0[];
extern char g_1defdc0[];
extern void FUN_00220150();

/* net_initState 0x3431F0, 320 bytes */
/* desc: Called once by sys_main to clear the network buffers and globals and initialise the network libraries. */
void net_initState(void)
{
    int i;
    g_9e9478 = 0;
    g_9e9598 = 0;
    g_9e9590 = 0;
    g_1dedd90 = 0;
    FUN_001272d8((void *)g_3d40a8, 0, 0x44);
    FUN_001272d8(g_1de00e0, 0, 0x41E0);
    FUN_001272d8(g_1ddfe80, 0, 0x210);
    FUN_001272d8(&g_1dfbea8, 0, 4);
    for (i = 0; i < 20; i++) {
        FUN_001272d8(&g_9bef90[i], 0xFF, 0x20);
        g_9bef90[i].b[32] = 0;
        FUN_001272d8(&g_9bece0[i], 0xFF, 0x20);
        g_9bece0[i].b[32] = 0;
    }
    FUN_00225ef8(0);
    FUN_00220150(0, 0x1E, 0x22, 0, 0, 0);
    FUN_00224798();
    FUN_0020ed00(0x11, 1);
    FUN_002eb928(2, 2, g_1defdc0, 0xA000);
}
