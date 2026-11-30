#include "symbols.h"
void FUN_0034fce0(void);

/* FUN_0034fc60 0x34FC60, 128 bytes */
void FUN_0034fc60(void)
{
    int buf[3];

    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = g_1de4370 * 20 + 1;
    buf[2] = 20;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(FUN_0034fce0);
}
