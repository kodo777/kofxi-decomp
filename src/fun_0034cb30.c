#include "symbols.h"

void FUN_0034cb90(void);

/* FUN_0034cb30 0x34CB30, 96 bytes */
void FUN_0034cb30(void)
{
    int buf[4];

    clearBuf_1de4380();
    buf[0] = g_1dedd80;
    buf[2] = 0;
    buf[1] = 100;
    buf[3] = 1;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034cb90);
}
