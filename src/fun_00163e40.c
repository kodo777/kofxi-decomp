#include "symbols.h"

extern int crash_unalignedStore(int a, int b);

/* FUN_00163e40 0x163E40, 64 bytes */
int FUN_00163e40(int a)
{
    int r;
    g_9b47d0 = 1;
    r = crash_unalignedStore(a, 0);
    if (r == 0) {
        return 0;
    }
    return r;
}
