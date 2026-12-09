#include "symbols.h"

/* file_resetAsyncLoad 0x163E00, 64 bytes */
/* desc: Cancels the async load on handle g_9b47d8 via file_cancelAsyncLoad and sets the load-state flags g_9b47c8 and g_9b47b8 to
 * 1. */
void file_resetAsyncLoad(void)
{
    file_cancelAsyncLoad(g_9b47d8);
    g_9b47c8 = 1;
    g_9b47b8 = 1;
}
