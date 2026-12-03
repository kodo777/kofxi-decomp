#include "symbols.h"

/* net_requestServerListFresh 0x347390, 64 bytes */
/* desc: Sends request 0x4210 and continues with net_serverSelectInitFresh on reply. */
void net_requestServerListFresh(void)
{
    FUN_0020fe58(g_1ddeab8, 0x4210, 0, 0);
    net_setAwaitReplyNext(net_serverSelectInitFresh);
}
