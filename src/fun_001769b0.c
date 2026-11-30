#include "symbols.h"

extern int g_9bad78;
extern void heap_arenaFree(int *id, unsigned addr);

/* result_freeHeapPtr 0x1769B0, 64 bytes */
/* desc: Frees a pointer from the demo load arena if set and nulls it. */
void result_freeHeapPtr(unsigned *p)
{
    if (*p != 0) {
        heap_arenaFree(&g_9bad78, *p);
        *p = 0;
    }
}
