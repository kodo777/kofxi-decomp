#include "symbols.h"

extern char *g_3d4068;
extern void FUN_0034cda0(void);

/* FUN_0034cd10 0x34CD10, 144 bytes */
void FUN_0034cd10(void)
{
    int buf[4];

    FUN_001272d8(buf, 0, 16);
    buf[0] = *(int *)(g_3d4068 + 0xa4);
    buf[1] = 4;
    FUN_00129f70(&buf[2], s_4050c0);
    g_1dedd80 = *(int *)(g_3d4068 + 0xa4);
    FUN_0020fe58(g_1ddeab8, 0x3130, buf, 16);
    net_setAwaitReplyNext(FUN_0034cda0);
}
