#include "symbols.h"

typedef struct Slot171b30 {
    unsigned short f0, f2, f4, f6, f8, fa, fc;
    char pad[558 - 14];
} Slot171b30;

extern Slot171b30 D_9B48C0[];

/* pad_getSlotInput 0x171B30, 176 bytes */
/* desc: Returns the input word of the requested kind from a player's input slot. */
unsigned short pad_getSlotInput(int i, unsigned int k)
{
    Slot171b30 *p;
    pad_slotAccessStub();
    p = &D_9B48C0[i];
    switch (k) {
    case 0: return p->f2;
    case 1: return p->f4;
    case 2: return p->f6;
    case 3: return p->f8;
    case 4: return p->f0;
    case 7: return p->fa;
    case 8: return p->fc;
    }
    return 0;
}
