#include "symbols.h"
#include "slot.h"

typedef struct Pair {
    short a;
    short b;
} Pair;

extern short g_35e3b0; /* 0x35E3B0 */
extern short g_35e3b2; /* 0x35E3B2 */

/* snd_findSeSlot 0x14CE20, 208 bytes */
/* desc: Returns the first free slot in a range, else the lowest-priority one if it is below the given priority, else 0xff. */
unsigned char snd_findSeSlot(unsigned char a, unsigned char b, unsigned char c)
{
    volatile Pair best;
    unsigned char i;

    best.a = g_35e3b0;
    best.b = g_35e3b2;
    if (a > b) {
        return 0xff;
    }
    for (i = a; i < b; i++) {
        Slot *s = &g_slots[i];
        if (s->f0 == 0) {
            return i;
        }
        if (s->f414a < (unsigned short)best.b) {
            best.a = i;
            best.b = s->f414a;
        }
    }
    if (c <= (unsigned short)best.b) {
        return 0xff;
    }
    return best.a;
}
