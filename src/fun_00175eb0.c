#include "symbols.h"

/* side_resetDamageState 0x175EB0, 48 bytes */
/* desc: Clears a few related globals and the per-side damage record groups. */
void side_resetDamageState(void)
{
    g_9ba208 = 0;
    g_9ba20c = 0;
    g_debugFlags = 0;
    g_9ba200 = 0;
    g_9ba204 = 0;
    side_clearDamageRecords();
}
