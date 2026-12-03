#include "symbols.h"

/* net_autoMatchRequestPage 0x34F710, 128 bytes */
/* desc: Requests the 20-entry room page g_1de4370 for the auto-match search handled by FUN_0034f790. */
void net_autoMatchRequestPage(void)
{
    int buf[3];
    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = g_1de4370 * 5 * 4 + 1;
    buf[2] = 20;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(FUN_0034f790);
}
