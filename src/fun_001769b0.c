#include "symbols.h"

extern int g_9bad78;
extern void heap_arenaFree(int *id, unsigned addr);

/* FUN_001769b0 0x1769B0, 64 bytes */
void FUN_001769b0(unsigned *p)
{
    if (*p != 0) {
        heap_arenaFree(&g_9bad78, *p);
        *p = 0;
    }
}
