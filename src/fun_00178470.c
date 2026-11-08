#include "symbols.h"

/* FUN_00178470 0x178470, 240 bytes */
int FUN_00178470(int a, int b)
{
    unsigned i;    if (FUN_00176a50(a & 0xff)) {
        for (i = 0; i < 15; i++) {
            if ((signed char)a == g_3dd770[i].k0 && (signed char)b == g_3dd770[i].k1)
                return g_3dd770[i].v;
        }
    } else {
        for (i = 0; i < 15; i++) {
            if ((signed char)a == g_3dd770[i].k0)
                return g_3dd770[i].v;
        }
    }
    return 0;
}
