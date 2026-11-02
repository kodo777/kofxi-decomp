#include "symbols.h"

extern void pool_freeBlockCoalesce(int p);

/* FUN_0018f420 0x18F420, 64 bytes */
void FUN_0018f420(int *p)
{
    if (*p != 0) {
        pool_freeBlockCoalesce(*p);
        *p = 0;
    }
}
