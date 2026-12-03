#include "symbols.h"

extern char *g_3d4060;

/* fun_00348340 0x348340, 112 bytes */
/* desc: Sends request 0x4220 for an empty slot using the newly typed text. */
void net_sendNewServerEntry(void)
{
    int buf[9];

    FUN_001272d8(buf, 0, 36);
    buf[0] = g_1de4378 + 1;
    FUN_0020d910((unsigned short *)&buf[1], (unsigned short *)(g_3d4060 + 0x220));
    FUN_0020fe58(g_1ddeab8, 0x4220, buf, 36);
    net_setAwaitReplyNext(net_requestServerListKeepSel);
}
