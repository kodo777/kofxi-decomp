#include "symbols.h"
#include "actor.h"

/* desc: Clears the transient bits of flags494 and of the state word without the rest of the state entry setup. */
void actor_clearStateEntryFlags(Actor *p) {
    unsigned v;
    p->flags494 &= 0xFDFFF010;
    p->state &= 0x80800001;
    v = p->flags494;
    if (!(v & 0x800000)) {
        p->flags494 = v & 0xFEFFFFFF;
    }
}
