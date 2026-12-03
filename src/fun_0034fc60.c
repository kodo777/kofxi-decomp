#include "symbols.h"
void FUN_0034fce0(void);

/* net_autoMatchRetryRequestPage 0x34FC60, 128 bytes */
/* desc: Requests a 20-entry room page for the second auto-match search handled by FUN_0034fce0. */
void net_autoMatchRetryRequestPage(void)
{
    int buf[3];

    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = g_1de4370 * 20 + 1;
    buf[2] = 20;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(FUN_0034fce0);
}
