#include "symbols.h"

extern unsigned short g_1dfbe92; /* 0x1DFBE92 */
extern unsigned char s_405230[]; /* 0x405230 */
extern void FUN_0034c350(void);

/* FUN_0034c2c0 0x34C2C0, 144 bytes */
void FUN_0034c2c0(void)
{
    int buf[4];
    clearBuf_1de4380();
    buf[0] = g_1dedd80;
    buf[1] = s_405230[g_1dfbe90];
    buf[2] = g_1dfbe92 * 20;
    buf[3] = 10;
    FUN_0020fe58(g_1ddeab8, 0x3530, buf, 16);
    net_setAwaitReplyNext(FUN_0034c350);
}
