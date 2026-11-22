/* NON-MATCHING best attempt: best 89.0%: loading prev (i1) before cur (i0) fixed the pre-loop block (82.1->89.0%). Remaining: target re-masks i0/j0 (andi 0xffff) right before sll for the index and sets acc=0 (t0) earlier; in the loop ours still loads c(j0) before computing j1 (pointer temps or q-first order no change). Static inline btn(p, u16 k) helper: 87.3%, no re-mask. Untried: i0 as int with (unsigned short) cast at index use, 2D array/struct view of the 0x120 history */
#include "symbols.h"

extern unsigned char D_9B48C0[];
extern void FUN_001717c0(void);

/* FUN_00171ff0 0x171FF0, 496 bytes */
unsigned short FUN_00171ff0(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    unsigned char *p;
    unsigned short pos;
    unsigned short cur, prev, rel, prs, acc;
    unsigned short i0, i1;
    int i;
    unsigned short ex = extra[5];

    FUN_001717c0();
    p = D_9B48C0 + pl * 0x22e;
    pos = *(unsigned short *)(p + 0x11c);
    i0 = (pos - n + 64) % 64;
    i1 = (i0 + 63) % 64;
    {
        unsigned char *pc = p + i0 * 4;
        unsigned char *pp = p + i1 * 4;
        prev = *(unsigned short *)(pp + 0x120);
        cur = *(unsigned short *)(pc + 0x120);
    }
    rel = prev & (cur ^ prev);
    prs = cur & (cur ^ prev);
    acc = 0;
    for (i = 0; i < 2; i++) {
        unsigned short j0 = (pos - (n + i) + 64) % 64;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short q = *(unsigned short *)(p + 0x120 + j1 * 4);
        unsigned short c = *(unsigned short *)(p + 0x120 + j0 * 4);
        unsigned short pr = c & (q ^ c);
        if (i == 0 && pr == 0)
            break;
        acc |= pr;
    }
    switch (mode) {
    case 0: return cur;
    case 1: return prev;
    case 2: return rel;
    case 3: return prs;
    case 4: return 0;
    case 5: return *(unsigned short *)(p + 0x21e);
    case 6: return 0;
    case 7: return ex;
    case 8: return acc;
    }
    return 0;
}
