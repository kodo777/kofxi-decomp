#include "symbols.h"
extern volatile unsigned short g_1dfbe96;

/* net_matchWaitLoop 0x3504f0, 64 bytes */
/* desc: counts down the timeout set by net_matchWaitInit and aborts the session when it expires */
void net_matchWaitLoop(void)
{
    g_1dfbe96 = g_1dfbe96 - 1;
    if (g_1dfbe96 == 0) {
        net_abortSession(13);
    }
}
