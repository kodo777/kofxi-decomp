#include "symbols.h"

extern unsigned short pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00127120(void *, void *, int);
extern int g_1dfbe80;
extern char *g_3d4060;

/* net_serverDeleteConfirmLoop 0x347EA0, 272 bytes */
/* desc: Yes/No loop that sends delete request 0x4230 for the entry or returns to the server list. */
void net_serverDeleteConfirmLoop(void)
{
    char buf[32];
    int pad;
    int s0;

    s0 = pad_readButtons(3, 0, 0);
    if (s0 & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        g_1de4378 = (g_1de4378 != 0) ^ 1;
    }
    if (s0 & 0x2000) {
        if (g_1de4378 == 0) {
            FUN_0014e3f0(0x126, 0);
            s0 = g_1dfbe80;
            FUN_001272d8(buf, 0, 0x20);
            FUN_00127120(buf, g_3d4060 + (s0 - 5) * 0x60, 0x20);
            FUN_0020fe58(g_1ddeab8, 0x4230, buf, 0x20);
            net_setAwaitReplyNext(net_requestServerListKeepSel);
        } else {
            FUN_0014e3f0(0x13e, 0);
            FUN_002099d0(net_serverSelectReturn);
        }
    }
}
