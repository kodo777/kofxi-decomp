#include "symbols.h"

/* FUN_0034e0e0 0x34E0E0, 128 bytes */
void FUN_0034e0e0(void)
{
    int buf[3];
    g_1de4370 = 0;
    g_1de4378 = -1;
    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = 1;
    buf[2] = 7;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(FUN_0034ecb0);
}
