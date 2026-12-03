#include "symbols.h"

/* net_requestServerListKeepSel 0x3473d0, 64 bytes */
/* desc: Sends request 0x4210 and continues with net_serverSelectInitKeepSel on reply. */
void net_requestServerListKeepSel(void)
{
    FUN_0020fe58(g_1ddeab8, 0x4210, 0, 0);
    net_setAwaitReplyNext(net_serverSelectInitKeepSel);
}
