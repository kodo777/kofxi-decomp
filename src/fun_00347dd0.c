#include "symbols.h"

extern char g_3d4310[];
extern int g_3d4410;
struct SV { int a; int b[16]; int c; int d; int e[16]; int f; };
extern struct SV g_1dedddc0;

/* net_serverSelectStoreAddr 0x347DD0, 96 bytes */
/* desc: Copies the server address and port from the reply packet and disconnects the current connection. */
void net_serverSelectStoreAddr(void)
{
    int *p;

    p = (int *)&g_1dedddc0 + 0x40 / 4 - 0x40 / 4;
    FUN_00129f70(g_3d4310, &p[0x40 / 4]);
    g_3d4410 = p[0x80 / 4];
    scene_setCurrentAndNext((int)net_closeSessionLoop, (SceneFn)net_lobbyConnectInit);
}
