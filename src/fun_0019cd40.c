#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type2C0 0x19CD40, 32 bytes */
/* desc: Writes 0x2C0 into the first halfword of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type2C0(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x2C0;
}
