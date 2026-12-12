#include "symbols.h"

/* desc: Turns a held guard into guard stun: +0x530 bit 0x400 (ground guard) sets flags494 |= 0x1600, bit 0x800 (air guard, likely) |= 0x1A00; 0x200 is the guarding bit. */
void actor_applyGuardStunFlags(Actor *p) {
    int f = p->contactResultBits;
    if (f & 0x400) {
        p->flags494 |= 0x1600;
    } else if (f & 0x800) {
        p->flags494 |= 0x1a00;
    }
}
