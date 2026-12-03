#include "symbols.h"

extern int g_1ddead0;
extern int g_3d40a0;
extern int g_3d4310;
extern int g_1ddff04;
extern int g_1de1158;
extern char g_405200[];
extern void *FUN_00127120(void *d, const void *s, int n);

/* desc: Sets the connection buffers for the lobby server and starts connecting. */
void net_lobbyConnectStart(void)
{
    g_1ddeab8 = (int)&g_1ddff04;
    g_1ddead0 = (int)&g_3d4310;
    g_3d40a0 = (int)&g_1de1158;
    scene_setCurrentAndNext((int)func_00346F30, (SceneFn)FUN_003485e0);
}

void FUN_003485e0(void)
{
    char buf[48];
    FUN_001272d8(buf, 0, 40);
    FUN_00127120(buf, g_1dedda0, 32);
    FUN_00129f70(buf + 32, (int)g_405200);
    FUN_0020fe58(g_1ddeab8, 12304, buf, 40);
    net_setAwaitReplyNext((void *)net_lobbyLoginReply);
}
