#include "symbols.h"

/* pad_resetKeyConfigState 0x1A3180, 144 bytes */
/* desc: Clears per-port key-config buffers and counters for both ports and re-registers them. */
void pad_resetKeyConfigState(void)
{
    g_9be8e4 = 0;
    g_9be8dc = 0;
    FUN_001272d8(g_9be8cb, 0, 6);
    FUN_0011da08(0, 0, g_9be8cb);
    g_9be984 = 0;
    g_9be97c = 0;
    FUN_001272d8(g_9be96b, 0, 6);
    FUN_0011da08(1, 0, g_9be96b);
}
