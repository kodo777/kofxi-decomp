#include "symbols.h"

/* net_checkLinkTimeout 0x343100, 128 bytes */
/* desc: Every 180 frames checks whether the network interface is up and returns -1 after more than 3 consecutive failures. */
int net_checkLinkTimeout(void)
{
    int a, b;
    a = g_1ddfe48 + 1;
    g_1ddfe48 = a;
    if (a > 180) {
        if (net_isInterfaceUp() == 0) {
            b = g_1ddfe40 + 1;
            g_1ddfe40 = b;
            if (b > 3) {
                return -1;
            }
        } else {
            g_1ddfe40 = 0;
        }
        g_1ddfe48 = 0;
    }
    return 0;
}
