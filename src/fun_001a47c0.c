#include "symbols.h"

/* net_loadKddiMessageData 0x1A47C0, 80 bytes */
/* desc: Loads a KDDI data file, with the index capped at 16, into the shared menu buffer. */
void net_loadKddiMessageData(int n)
{
    char buf[64];
    if (n >= 16) {
        n = 16;
    }
    FUN_001297c8(buf, s_3e68f0, n);
    file_loadDataSync(buf, (int)g_9eb7d8);
}
