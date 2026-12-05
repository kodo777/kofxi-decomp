#include "symbols.h"

/* actor_resetContactState 0x180070, 96 bytes */
/* desc: Clears the actor's contact result fields and related temporary flags. */
void actor_resetContactState(Actor *p)
{
    p->i530 = 0;
    p->i538 &= 0xF0000;
    p->h534 = 0;
    if (p->flags494 & 0x80) {
        p->h582 = 0;
        p->b4f0 &= 0xBF;
        p->flags494 &= ~0x100;
        p->gaugeLockTimer = 0xF0;
    }
}
