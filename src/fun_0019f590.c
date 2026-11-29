#include "symbols.h"

/* mem_setBytes 0x19F590, 16 bytes */
/* desc: byte-count memset wrapper, the byte counterpart of mem_setWords */
void *mem_setBytes(void *p, unsigned char v, int n)
{
    return FUN_001272d8(p, v, n);
}
