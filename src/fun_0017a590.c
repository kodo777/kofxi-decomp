#include "symbols.h"

/* result_endMessTask 0x17A590, 64 bytes */
/* desc: Ends the demo message task if one is running and clears its pointer. */
void result_endMessTask(void)
{
    if (g_9ba344 != 0) {
        task_destroy(g_9ba344);
        g_9ba344 = 0;
    }
}
