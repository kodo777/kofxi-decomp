#include "symbols.h"

extern void *FUN_00127120(void *d, const void *s, int n);

/* fun_0034a990 0x34A990, 112 bytes */
/* desc: Sends request 0x3540 for a page of the recent list. */
void net_requestRecentList(void)
{
    struct {
        int a;
        char buf[32];
        int b;
        int c;
    } m;

    m.c = 5;
    m.a = 0;
    m.b = g_1dfbe90 * 5;
    FUN_00127120(m.buf, g_1dedda0, 32);
    FUN_0020fe58(g_1ddeab8, 0x3540, &m, 44);
    net_setAwaitReplyNext(FUN_0034aa00);
}
