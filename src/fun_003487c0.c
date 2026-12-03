#include "symbols.h"

/* fun_003487c0 0x3487C0, 112 bytes */
/* desc: Sends request 0x3120 for the list shown on the category selection screen. */
void net_requestCategoryList(void)
{
    int buf[4];

    FUN_001272d8(buf, 0, 16);
    buf[0] = g_1dedd80;
    buf[2] = 0;
    buf[1] = 2;
    buf[3] = 6;
    FUN_0020fe58(g_1ddeab8, 0x3120, buf, 16);
    net_setAwaitReplyNext(net_categorySelectInit);
}
