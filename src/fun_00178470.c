#include "symbols.h"

/* result_getClearResGroupId 0x178470, 240 bytes */
/* desc: Looks up the clear-demo resource id for a character, also matching the variant for characters that have flag bit 2. */
char *result_getClearResGroupId(int a, int b)
{
    unsigned i;    if (result_hasClearResSecondKey(a & 0xff)) {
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
