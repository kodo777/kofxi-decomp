#include "symbols.h"

extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern int g_1dedd88;
extern int g_1dedddc0;

/* net_lobbyLoginReply 0x348650 */
/* desc: Stores the id from the login reply and moves to the next request. */
void net_lobbyLoginReply(void)
{
    g_1dedd88 = g_1dedddc0;
    g_1dedd90 = 0;
    FUN_002099d0(FUN_00348680);
}

/* 0x348680 */
void FUN_00348680(void)
{
    char buf[32];
    FUN_00127120(buf, g_1dedda0, 32);
    FUN_0020fe58(g_1ddeab8, 13600, buf, 32);
    net_setAwaitReplyNext((void *)net_playerInfoReply);
}
