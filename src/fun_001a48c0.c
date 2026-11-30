#include "symbols.h"

/* FUN_001a48c0 0x1A48C0, 80 bytes */
void FUN_001a48c0(int n)
{
    char buf[32];
    FUN_001297c8(buf, s_3e6960, n / 32, n);
    file_loadDataSync(buf, (int)g_9eb7d8);
}
