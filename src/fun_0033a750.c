#include "symbols.h"

/* practice_needsFightReload 0x33A750, 64 bytes */
/* desc: Returns whether option o7 or o9 differs from the value saved when the settings menu opened, which requires reloading the
 * fight. */
int practice_needsFightReload(void)
{
    if (g_1dde86f != g_practice.o7) {
        return 1;
    }
    return g_1dde871 != g_practice.o9;
}
