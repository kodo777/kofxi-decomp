#include "symbols.h"

/* net_requestRoomList 0x34E0E0, 128 bytes */
/* desc: Resets the page and cursor and requests the first seven-entry page of the room list. */
void net_requestRoomList(void)
{
    int buf[3];
    g_1de4370 = 0;
    g_1de4378 = -1;
    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = 1;
    buf[2] = 7;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(net_roomListReply);
}
