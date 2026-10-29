#include "symbols.h"

/* mem_setWords 0x19F5B0, 16 bytes */
void *mem_setWords(void *dst, int v, int n)
{
    return FUN_001272d8(dst, v, n * 4);
}
