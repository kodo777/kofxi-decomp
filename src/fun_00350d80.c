#include "symbols.h"

/* net_resetTimeout 0x350D80, 16 bytes */
/* desc: Clears the frame counter that net_tickTimeout increments. */
void net_resetTimeout(void)
{
    g_1de4310 = 0;
}
