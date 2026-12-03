#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type217 0x19CB00, 32 bytes */
/* desc: Writes 0x217 and 0x12C into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type217(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x217;
    p->c = 0x12c;
}
