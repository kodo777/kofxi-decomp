#include "symbols.h"

void FUN_0034d980(void);

/* D_34D910 0x34D910, 112 bytes */
void D_34D910(void)
{
    int buf[4];
    FUN_001272d8(buf, 0, 16);
    buf[0] = g_1dedd80;
    buf[2] = 0;
    buf[1] = 2;
    buf[3] = 6;
    FUN_0020fe58(g_1ddeab8, 0x3120, buf, 16);
    net_setAwaitReplyNext(FUN_0034d980);
}
