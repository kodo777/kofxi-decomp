#include "symbols.h"

extern void FUN_0010f948(char *fmt, ...);

/* desc: Sends a 0x54-byte request (id 0x1120) with room settings, then awaits the reply in net_roomCreatedInit. */
void net_sendCreateRoomRequest(void)
{
    int sp[21];
    unsigned char v;
    int t;

    if (g_1dedd90 == 0) {
        v = g_9e94f0;
    } else {
        v = g_9e94f8;
    }
    t = 0;
    t += g_9e9500;
    t = ((t << 8) + g_1dfbea9) << 8;
    t += g_1dfbea8;
    FUN_001272d8(sp, 0, 0x54);
    sp[0] = g_3d40b0;
    FUN_00129f70(&sp[1], s_4050c0);
    sp[4] = v;
    sp[3] = t;
    FUN_00129f70(&sp[5], s_4050c0);
    g_9e9490 = 1;
    g_9e9488 = 0;
    FUN_0010f948(s_4052e0);
    FUN_0020fe58(g_1ddeab8, 0x1120, sp, 0x54);
    net_setAwaitReplyNext(net_roomCreatedInit);
}
