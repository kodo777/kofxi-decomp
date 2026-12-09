#include "symbols.h"

typedef struct { short a, b, c, d; } E8;

/* actor_setEntry100Type203Dur600_5 0x19C920, 32 bytes */
/* desc: identical body to actor_setEntry100Type203Dur600: writes 0x203 and 0x258 into the indexed 8-byte entry at actor+0x100. */
void actor_setEntry100Type203Dur600_5(char *a, unsigned short i)
{
    E8 *p = (E8 *)(a + 0x100) + i;
    p->a = 0x203;
    p->c = 0x258;
}
