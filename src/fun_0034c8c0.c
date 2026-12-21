#include "symbols.h"

extern unsigned short g_1dfbe92; /* 0x1DFBE92 */
void FUN_0034c940(void);         /* 0x34C940 */

/* FUN_0034c8c0 0x34C8C0, 128 bytes */
void FUN_0034c8c0(void)
{
    int buf[4];
    clearBuf_1de4380();
    buf[0] = g_1dedd80;
    buf[1] = 200;
    buf[2] = g_1dfbe92 * 20;
    buf[3] = 10;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034c940);
}
