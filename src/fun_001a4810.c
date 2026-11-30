#include "symbols.h"

/* net_loadDnasMessageData 0x1A4810, 144 bytes */
/* desc: Loads the DNAS data file for a network authentication code from DNAS0 or DNAS1 into the shared menu buffer. */
void net_loadDnasMessageData(int a)
{
    char buf[64];

    if (a > 800) {
        a = 800;
    }
    if (a == 0) {
        FUN_001297c8(buf, s_3e6910, 3);
    } else if (a < 613) {
        FUN_001297c8(buf, s_3e6910, a);
    } else {
        FUN_001297c8(buf, s_3e6930, a);
    }
    file_loadDataSync(buf, (int)g_9eb7d8);
}
