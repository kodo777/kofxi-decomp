#include "symbols.h"

/* FUN_001a47c0 0x1A47C0, 80 bytes */
void FUN_001a47c0(int n)
{
    char buf[64];
    if (n >= 16) {
        n = 16;
    }
    FUN_001297c8(buf, s_3e68f0, n);
    file_loadDataSync(buf, (int)g_9eb7d8);
}
