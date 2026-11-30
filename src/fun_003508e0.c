#include "symbols.h"

/* FUN_003508e0 0x3508E0, 96 bytes */
void FUN_003508e0(void)
{
    int v;

    FUN_001272d8(&v, 0, 4);
    v = g_3d40b0;
    FUN_0020fe58(g_1ddeab8, 0x1210, &v, 4);
    net_setAwaitReplyNext(net_roomEnterAwaitReply);
}
