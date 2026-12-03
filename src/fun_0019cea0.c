#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type203 0x19CEA0, 32 bytes */
/* desc: Writes 0x203 and 0x3C into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x203;
    p->c = 0x3c;
}
