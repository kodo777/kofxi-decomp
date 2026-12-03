#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_clearEntry100Count 0x19CD90, 32 bytes */
/* desc: Clears the fourth halfword of the indexed 8-byte entry at actor+0x100. */
void actor_clearEntry100Count(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->d = 0;
}
