#include "symbols.h"

/* mem_setBlocks32 0x19F5C0, 16 bytes */
/* desc: Fills n 32-byte blocks by calling the byte fill with n * 32. */
void *mem_setBlocks32(void *p, int v, int n)
{
    return FUN_001272d8(p, v, n * 32);
}
