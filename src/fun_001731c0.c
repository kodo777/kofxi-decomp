#include "symbols.h"

typedef struct {
    short a0, a2;
    unsigned short flags;
    short a6, a8, aA, aC, aE, a10, a12, a14, a16, a18;
    char pad[0x22E - 0x1A];
} Slot1731c0;

extern Slot1731c0 D_9B48C0[];

/* pad_clearUnflaggedHoldTimes 0x1731C0, 160 bytes */
/* desc: Zeroes each of a slot's six button hold counters whose keep flag (0x100 to 0x2000) is not set. */
void pad_clearUnflaggedHoldTimes(int i)
{
    Slot1731c0 *p = &D_9B48C0[i];
    if (!(p->flags & 0x100)) {
        p->aE = 0;
    }
    if (!(p->flags & 0x200)) {
        p->a10 = 0;
    }
    if (!(p->flags & 0x400)) {
        p->a12 = 0;
    }
    if (!(p->flags & 0x800)) {
        p->a14 = 0;
    }
    if (!(p->flags & 0x1000)) {
        p->a16 = 0;
    }
    if (!(p->flags & 0x2000)) {
        p->a18 = 0;
    }
}
