#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type203Dur300_4 0x19C9A0, 32 bytes */
/* desc: identical body to actor_setEntry100Type203Dur300: writes 0x203 and 0x12C into the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203Dur300_4(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x203;
    p->c = 0x12c;
}
