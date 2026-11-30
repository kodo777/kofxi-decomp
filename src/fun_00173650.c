#include "symbols.h"

typedef struct Slot173650 {
    char pad[0xE];
    unsigned short v[6];
    char pad2[0x22E - 0x1A];
} Slot173650;

extern Slot173650 D_9B48C0[];

/* pad_checkSlotHoldTimes 0x173650, 336 bytes */
/* desc: Tests whether any or all of the masked buttons have been held for at least the given number of frames. */
int pad_checkSlotHoldTimes(int i, unsigned short a, unsigned short b, int all)
{
    unsigned short m = 0;
    Slot173650 *p;
    pad_slotAccessStub();
    p = &D_9B48C0[i];
    if (b <= p->v[0]) m |= 0x100;
    if (b <= p->v[1]) m |= 0x200;
    if (b <= p->v[2]) m |= 0x400;
    if (b <= p->v[3]) m |= 0x800;
    if (b <= p->v[4]) m |= 0x1000;
    if (b <= p->v[5]) m |= 0x2000;
    if (all) {
        if (a == (a & m)) {
            return 1;
        }
    } else if (a & m) {
        return 1;
    }
    return 0;
}
