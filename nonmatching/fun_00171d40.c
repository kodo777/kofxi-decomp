/* NON-MATCHING best attempt: best 92.0%: int i0 + separate 'int k = (unsigned short)i0' (index re-mask, case 6 masks int i0 again) fixed the prologue (88.2->91.8%), prev^cur operand order fixed xor (92.0%); left: loop hoists e[j0] load before j1 (target computes j0,j1 then re-masks j0 and loads both after; int t/int j0=(ushort)t split did not help), acc/i in t2/a3 vs t1/t2, prs/rel in t1/t0 vs a3/t0; inline helper slotA no effect */
#include "symbols.h"

typedef struct {
    char pad0[0x1A];
    unsigned short head;
    struct { unsigned short b, a; } e[64];
    unsigned short pos;
    char pad1[0x22E - 0x11E];
} Slot171d40;

extern Slot171d40 D_9B48C0[];
extern void FUN_001717c0(void);

static inline unsigned short slotA(Slot171d40 *p, unsigned short k)
{
    return p->e[k].a;
}

/* FUN_00171d40 0x171D40, 512 bytes */
unsigned short FUN_00171d40(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    Slot171d40 *p;
    unsigned short cur, prev, acc;
    unsigned short prs, rel;
    int i0;
    int k;
    unsigned short i1;
    int i;
    unsigned short ex = extra[5];

    FUN_001717c0();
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
        unsigned short q = slotA(p, j1);
        unsigned short c = slotA(p, j0);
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
