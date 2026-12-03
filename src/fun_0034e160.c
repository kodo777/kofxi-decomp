#include "symbols.h"

/* net_requestRoomListPage 0x34E160, 128 bytes */
/* desc: Requests the seven-entry room list page selected by g_1de4370. */
void net_requestRoomListPage(void)
{
    int buf[3];
    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = g_1de4370 * 7 + 1;
    buf[2] = 7;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(net_roomListReply);
}
