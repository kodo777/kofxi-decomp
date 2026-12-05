#include "symbols.h"

/* actor_resetContactState 0x180070, 96 bytes */
/* desc: Clears the actor's contact result fields and related temporary flags. */
void actor_resetContactState(Actor *p)
{
    p->contactResultBits = 0;
    p->branchEntryBits &= 0xF0000;
    p->contactEffectBits = 0;
    if (p->flags494 & 0x80) {
        p->timedModeTimer = 0;
        p->activationReqBits &= 0xBF;
        p->flags494 &= ~0x100;
        p->gaugeLockTimer = 0xF0;
    }
}
