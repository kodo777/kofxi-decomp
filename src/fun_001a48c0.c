#include "symbols.h"

/* net_loadMessageFile 0x1A48C0, 80 bytes */
/* desc: Formats the NET_MES/NTMESSxx.DAT path from the index and synchronously loads it into the message buffer. */
void net_loadMessageFile(int n)
{
    char buf[32];
    FUN_001297c8(buf, s_3e6960, n / 32, n);
    file_loadDataSync(buf, (int)g_9eb7d8);
}
