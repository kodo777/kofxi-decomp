#include "symbols.h"

extern void FUN_002099d0(void (*fn)(void));
extern void FUN_0010f948(char *s, int a);

/* FUN_0034f670 0x34F670, 160 bytes */
void FUN_0034f670(void)
{
    g_1dfbe70 = 0;
    FUN_002099d0(FUN_0034f690);
}

void FUN_0034f690(void)
{
    int buf[3];
    FUN_0010f948(s_4052c0, g_1dfbe70);
    g_1de4370 = 0;
    FUN_001272d8(buf, 0, 12);
    buf[0] = g_1dedd80;
    buf[1] = 1;
    buf[2] = 20;
    FUN_0020fe58(g_1ddeab8, 5136, buf, 12);
    net_setAwaitReplyNext(FUN_0034f790);
}
