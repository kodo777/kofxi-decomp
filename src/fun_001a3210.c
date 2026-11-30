#include "symbols.h"

/* pad_isAnyPortDisconnected 0x1A3210, 48 bytes */
/* desc: Returns nonzero if either controller port reports state 0. */
int pad_isAnyPortDisconnected(void)
{
    if (g_9bea38 == 0) {
        return 1;
    }
    return g_9bea3c == 0;
}
