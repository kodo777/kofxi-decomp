#include "symbols.h"

extern unsigned short g_1dfbe96;
extern void FUN_002099d0(SceneFn fn);
extern void net_serverEntryFailConfirmInit(int);
extern void net_categoryEnterFailConfirmInit(int);
extern void net_autoMatchInit(int);
extern void net_findRoomInit(int);

/* net_awaitReplyLoop 0x3470C0, 416 bytes */
/* desc: waits for the server reply, dispatches to a handler by reply code or the stored next state, and aborts on error or timeout */
void net_awaitReplyLoop(void)
{
    if (g_1ddeac0) {
        switch (g_1ddeac8) {
        case 3:
            if (g_1ddfe7b) {
                if (g_1ddfe72 == 0x4221) {
                    FUN_002099d0(net_serverEntryFailConfirmInit);
                    return;
                } else if (g_1ddfe72 == 0x3131) {
                    FUN_002099d0(net_categoryEnterFailConfirmInit);
                    return;
                } else if (g_1ddfe72 == 0x1121) {
                    if (g_1dedd90 && g_1dfbea9)
                        FUN_002099d0(net_autoMatchInit);
                    else
                        FUN_002099d0(net_findRoomInit);
                    return;
                } else {
                    net_abortSession(15);
                    return;
                }
            } else {
                if (g_1ddfe72 == 0x1121)
                    g_9e9478 = 0x10000;
                FUN_002099d0(g_92f78c);
            }
            break;
        case -2:
            net_abortSession(13);
            break;
        case -1:
        case 5:
            net_abortSession(15);
            break;
        }
    }
    g_1dfbe96--;
    if (g_1dfbe96 == 0)
        net_abortSession(13);
}
