#include "symbols.h"

/* actor_markAttackContact 0x1800F0, 48 bytes */
void actor_markAttackContact(Actor *p)
{
    p->flags494 &= 0xFF81FFFF;
    p->flags494 |= 0x60000;
}
