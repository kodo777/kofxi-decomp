#include "symbols.h"

/* pause_prevCommandListPage 0x3121B0, 160 bytes */
/* desc: Steps back to the previous command list page, wrapping to the last page that exists. */
void pause_prevCommandListPage(void)
{
    int n;

    if (g_1d4d938 != 0) {
        g_1d4d938 = g_1d4d938 - 1;
        return;
    }
    n = g_1d4d920 - 1;
    g_1d4d938 = n;
    n = !pause_hasCommandListPage(*(unsigned char *)&g_1d4d940, n & 0xff);
    if (n) {
        do {
            n = g_1d4d938 - 1;
            g_1d4d938 = n;
        } while (!pause_hasCommandListPage(*(unsigned char *)&g_1d4d940, n & 0xff));
    }
}
