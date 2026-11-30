#include "symbols.h"

/* net_sendRoomEnterRequest 0x3508E0, 96 bytes */
/* desc: Sends a 4-byte request (id 0x1210) carrying the room id, then awaits net_roomEnterAwaitReply. */
void net_sendRoomEnterRequest(void)
{
    int v;

    FUN_001272d8(&v, 0, 4);
    v = g_3d40b0;
    FUN_0020fe58(g_1ddeab8, 0x1210, &v, 4);
    net_setAwaitReplyNext(net_roomEnterAwaitReply);
}
