#include "symbols.h"

/* fun_00312140 0x312140, 112 bytes */
/* desc: Advances to the next command list page, wrapping to the first. */
void pause_nextCommandListPage(void)
{
    int n;

    if (g_1d4d938 == g_1d4d920 - 1) {
        g_1d4d938 = 0;
    } else {
        n = g_1d4d938 + 1;
        g_1d4d938 = n;
        if (pause_hasCommandListPage(*(unsigned char *)&g_1d4d940, n & 0xff) == 0) {
            g_1d4d938 = 0;
        }
    }
}
