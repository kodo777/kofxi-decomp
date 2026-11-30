#include "symbols.h"

/* FUN_001a4810 0x1A4810, 144 bytes */
void FUN_001a4810(int a)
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
