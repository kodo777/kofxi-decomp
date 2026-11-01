#include "symbols.h"

extern int g_9bad78;
extern void FUN_001a5390(int *id, unsigned addr);

/* FUN_001769b0 0x1769B0, 64 bytes */
void FUN_001769b0(unsigned *p)
{
    if (*p != 0) {
        FUN_001a5390(&g_9bad78, *p);
        *p = 0;
    }
}
