#include "symbols.h"

/* desc: Sets bits in flags494 according to which activation type bit is set in the field at 0x530. */
void actor_applyActivationFlags(Actor *p) {
    int f = p->contactResultBits;
    if (f & 0x400) {
        p->flags494 |= 0x1600;
    } else if (f & 0x800) {
        p->flags494 |= 0x1a00;
    }
}
