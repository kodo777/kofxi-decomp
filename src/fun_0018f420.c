#include "symbols.h"

extern void pool_freeBlockCoalesce(int p);

/* heap_freeAndClear 0x18F420, 64 bytes */
/* desc: Frees the pool block held in a pointer variable, if any, and zeroes the variable. */
void heap_freeAndClear(int *p)
{
    if (*p != 0) {
        pool_freeBlockCoalesce(*p);
        *p = 0;
    }
}
