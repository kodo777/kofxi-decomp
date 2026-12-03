#include "symbols.h"

/* mem_setHalves 0x19F5A0, 16 bytes */
/* desc: Fills n 2-byte units by calling the byte fill with n * 2. */
void *mem_setHalves(void *p, unsigned short v, int n)
{
    return FUN_001272d8(p, v, n * 2);
}
