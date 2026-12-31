#include "symbols.h"
void net_roomReadyStartFade(void);

extern unsigned char g_9e94f0;
extern unsigned char g_1dfbea8;
extern unsigned char g_1dfbea9;
extern int g_1dedddc0;
extern char s_4050c0[];
extern char s_4050d0[];
extern void FUN_0010f948(char *s);   /* 0x3503F0 */

/* net_createRoomReply 0x350150, 256 bytes */
/* desc: Takes the new room id from the reply to the 0x1110 packet and sends the 0x1120 request for it. */
void net_createRoomReply(void)
{
    int buf[21];
    int v;

    if (g_1dedd90 == 0) {
        v = g_9e94f0;
    } else {
        v = g_9e94f8;
    }
    {
        int z = 0;
        z += v & 0xff;
        v = z;
    }
    v = ((v << 8) + g_1dfbea9) << 8;
    v = v + g_1dfbea8;
    g_3d40b0 = g_1dedddc0;
    FUN_001272d8(buf, 0, 0x54);
    buf[0] = g_3d40b0;
    FUN_00129f70(&buf[1], s_4050c0);
    buf[3] = v;
    FUN_00129f70(&buf[5], s_4050c0);
    g_9e9490 = 0;
    g_9e9488 = 1;
    FUN_0010f948(s_4050d0);
    FUN_0020fe58(g_1ddeab8, 0x1120, buf, 0x54);
    net_setAwaitReplyNext(net_roomReadyStartFade);
}
