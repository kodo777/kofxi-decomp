/* NON-MATCHING best attempt: best 89.0% (saved do-while form kept). Tried 2026-12-16: static inline padBtn(p, u16 idx) for the history load, hoping the param copy gives the target's re-mask andi of i0/j0 before sll (i1/j1 not re-masked): 87.3%, the inline copy is optimised away, no re-mask; for(;;) with if(++i>=2) break and acc/i declared first: 88.0%. Target pads with 3 nops (2 after the break beqz, 0x172130 latch is 16-aligned, 1 after the loop bnez): maybe loop alignment, not a C construct. Untried: macro index, int i0 passed through a u16 cast in the index. */
#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

extern unsigned char g_padSlots[];
extern void pad_slotAccessStub(void);

/* FUN_00171ff0 0x171FF0, 496 bytes */
#pragma push
#pragma opt_rotateloops off
unsigned short FUN_00171ff0(int pl, int mode, int n)
{
    volatile unsigned short extra[12];
    unsigned char *p;
    unsigned short pos;
    unsigned short cur, prev, rel, prs, acc;
    unsigned short i0, i1;
    int i;
    unsigned short ex = extra[5];

    pad_slotAccessStub();
    p = g_padSlots + pl * 0x22e;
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
    i = 0;
    do {
        unsigned short j0 = (pos - (n + i) + 64) % 64;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short q = *(unsigned short *)(p + 0x120 + j1 * 4);
        unsigned short c = *(unsigned short *)(p + 0x120 + j0 * 4);
        unsigned short pr = c & (q ^ c);
        if (i == 0 && pr == 0)
            break;
        acc |= pr;
        i++;
    } while (i < 2);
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
#pragma pop
