#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_clearEntry100Count_2 0x19CE10, 32 bytes */
/* desc: identical body to actor_clearEntry100Count; clears the fourth halfword of the indexed entry at actor+0x100. */
void actor_clearEntry100Count_2(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->d = 0;
}
