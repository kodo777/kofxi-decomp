#include "symbols.h"


/* result_freeHeapPtr 0x1769B0, 64 bytes */
/* desc: Frees a pointer from the demo load arena if set and nulls it. */
void result_freeHeapPtr(void *slot)
{
    void **p = (void **)slot;

    if (*p != 0) {
        heap_arenaFree(&g_9bad78, (unsigned)*p);
        *p = 0;
    }
}
