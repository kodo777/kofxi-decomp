#include "symbols.h"

extern void *FUN_00127120(void *p, int v, int n);

/* FUN_0019f680 0x19F680, 16 bytes */
void *FUN_0019f680(void *p, int v, int n)
{
    return FUN_00127120(p, v, n * 2);
}
