#include "symbols.h"

/* actor_beginStateEntry 0x16B500, 512 bytes */
/* desc: Common start of the state entry handlers: turns around if requested, sets follow-up values and clears transient flags. */
void actor_beginStateEntry(Actor *a)
{
    if (a->state & 1)
        actor_turnAround((char *)a);
    if (a->flags494 & 1) {
        switch (((unsigned)a->branchEntryBits & 0xf0000) >> 16) {
        case 5:
            a->hitCheckTimer = 2;
            a->catchCheckTimer = 9;
            a->t502 = 3;
            break;
        case 8:
            a->hitCheckTimer = 2;
            a->catchCheckTimer = 9;
            a->t502 = 3;
            break;
        case 0:
            a->hitCheckTimer = 2;
            a->catchCheckTimer = 6;
            a->t502 = 3;
            break;
        case 1: case 2: case 3: case 4: case 6: case 7:
            break;
        }
    }
    switch (a->prevAnimId) {
    case 40: case 44: case 48: case 52: case 41: case 45:
    case 49: case 53: case 42: case 46: case 50: case 54:
        if (a->flags494 & 0x400) {
            a->hitCheckTimer = 0;
            a->catchCheckTimer = 6;
            a->t502 = 3;
        }
        break;
    case 77:
        a->hitCheckTimer = 2;
        a->catchCheckTimer = 9;
        a->t502 = 0;
        break;
    }
    a->flags494 &= 0xfdfff010;
    a->flags490 &= 0xfffffc00;
    if (!(a->flags494 & 0x800000)) {
        a->flags494 &= 0xfeffffff;
    }
    a->timer = 0;
}
