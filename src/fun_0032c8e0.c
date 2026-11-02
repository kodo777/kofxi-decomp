#include "symbols.h"

extern void pool_freeBlockCoalesce(int p);

/* fun_0032c8e0 0x32C8E0, 80 bytes */
void FUN_0032c8e0(int i)
{
    int *p = &g_1dcf380 + i;
    if (*p != 0) {
        pool_freeBlockCoalesce(*p);
    }
    *p = 0;
}
