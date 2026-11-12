/* NON-MATCHING best attempt: best 88.2%: reg alloc differs (target keeps masked i0 in a2, cur in a2, acc/i in t1/t2 after prs/rel; ours puts acc/i in a3/a2 and cur in a6); extra[5] volatile frame trick, struct indexing, prev-before-cur load order, int i0 with ushort casts, decl order tried */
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

/* FUN_00171d40 0x171D40, 512 bytes */
unsigned short FUN_00171d40(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    Slot171d40 *p;
    unsigned short cur, prev, acc;
    unsigned short prs, rel;
    int i0;
    unsigned short i1;
    int i;
    unsigned short ex = extra[5];

    FUN_001717c0();
    p = &D_9B48C0[pl];
    i0 = (p->head - n + 64) % 64;
    i1 = ((unsigned short)i0 + 63) % 64;
    prev = p->e[i1].a;
    cur = p->e[(unsigned short)i0].a;
    prs = cur & (cur ^ prev);
    rel = prev & (cur ^ prev);
    acc = 0;
    for (i = 0; i < 2; i++) {
        unsigned short j0 = (p->pos - (n + i) + 64) % 64;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short c = p->e[j0].a;
        unsigned short q = p->e[j1].a;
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
