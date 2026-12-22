#include "symbols.h"

void FUN_0034cf90(void);

/* FUN_0034cf10 0x34CF10, 128 bytes */
void FUN_0034cf10(void)
{
    int buf[3];
    clearBuf_1de4380();
    FUN_001272d8(buf, 0, 12);
    buf[0] = 0;
    buf[1] = g_1de4370 * 5 * 4 + 1;
    buf[2] = 10;
    FUN_0020fe58(g_1ddeab8, 0x1410, buf, 12);
    net_setAwaitReplyNext(FUN_0034cf90);
}
