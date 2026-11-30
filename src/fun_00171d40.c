#include "symbols.h"

typedef struct {
    char pad0[0x1A];
    unsigned short head;
    struct { unsigned short b, a; } e[64];
    unsigned short pos;
    char pad1[0x22E - 0x11E];
} Slot171d40;

extern Slot171d40 D_9B48C0[];

static inline unsigned short slotA(Slot171d40 *p, unsigned short k)
{
    return p->e[k].a;
}

/* pad_getSlotHistoryInput 0x171D40, 512 bytes */
#pragma push
#pragma opt_dead_assignments off
/* desc: Returns the requested input kind (held, pressed, released and so on) from a slot's history a given number of entries back. */
unsigned short pad_getSlotHistoryInput(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    Slot171d40 *p;
    int i;
    unsigned short cur, prev;
    int i0;
    int k;
    unsigned short i1;
    unsigned short acc;
    unsigned short rel;
    unsigned short prs;
    unsigned short ex = extra[5];

    pad_slotAccessStub();
    p = &D_9B48C0[pl];
    i0 = (p->head - n + 64) % 64;
    k = (unsigned short)i0;
    i1 = (k + 63) % 64;
    prev = slotA(p, i1);
    cur = slotA(p, k);
    prs = cur & (prev ^ cur);
    rel = prev & (prev ^ cur);
    acc = 0;
    for (i = 0; i < 2; i++) {
        int t = (p->pos - (n + i) + 64) % 64;
        int j0 = (unsigned short)t;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short c = slotA(p, j0);
        unsigned short q = slotA(p, j1);
        unsigned short pr = c & (q ^ c);
        if (i == 0 && pr == 0)
            break;
        acc |= pr;
    }
    switch (mode) {
    case 0: return prev;
    case 1: return cur;
    case 2: return prs;
    case 3: return rel;
    case 4: return 0;
    case 5: return 0;
    case 6: return p->e[(unsigned short)i0].b;
    case 7: return ex;
    case 8: return acc;
    }
    return 0;
}
#pragma pop
