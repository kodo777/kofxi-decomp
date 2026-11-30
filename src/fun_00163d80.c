#include "symbols.h"

/* file_cancelAsyncLoad 0x163D80, 96 bytes */
/* desc: Closes the given load handle if open and clears the load state globals. */
void file_cancelAsyncLoad(void *p)
{
    int *q = (int *)p;
    if (*q != 0) {
        FUN_001b04a0(*q);
        *q = 0;
    }
    g_9b4798 = 0;
    g_9b47a0 = 0;
    g_9b47b0 = 0;
    g_9b47a8 = 0;
    g_9b47d0 = 0;
}
