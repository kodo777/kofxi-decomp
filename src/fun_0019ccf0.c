#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type207 0x19CCF0, 32 bytes */
/* desc: Writes 0x207 and 0x258 into the first and third halfwords of the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type207(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x207;
    p->c = 0x258;
}
