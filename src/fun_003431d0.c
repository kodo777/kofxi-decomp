#include "symbols.h"

/* net_resetLinkCheck 0x3431D0, 32 bytes */
/* desc: Clears the frame counter and failure counter of the periodic network interface check. */
void net_resetLinkCheck(void)
{
    g_1ddfe40 = 0;
    g_1ddfe48 = 0;
}
