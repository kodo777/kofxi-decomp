#include "symbols.h"

/* FUN_001a4740 0x1A4740, 128 bytes */
void FUN_001a4740(int a)
{
    char buf[256];

    if (a == 1000) {
        FUN_001297c8(buf, s_3e68b8, a);
    } else if (a == 1001) {
        FUN_001297c8(buf, s_3e68c8, a);
    } else {
        FUN_001297c8(buf, s_3e68d8, a);
    }
    file_loadDataSync(buf, (int)g_9eb7d8);
}
