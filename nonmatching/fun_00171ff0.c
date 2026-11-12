/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

extern void FUN_001717c0(void);

/* FUN_00171ff0 0x171FF0, 496 bytes */
unsigned short FUN_00171ff0(int pl, int mode, int n, int a3, int a4, unsigned short extra)
{
    unsigned char *p = (unsigned char *)0x9B48C0 + pl * 558;
    unsigned short pos = *(unsigned short *)(p + 0x11c);
    unsigned short cur, prev, rel, prs, acc;
    unsigned short i0, i1;
    int i;

    FUN_001717c0();
    i0 = (pos - n + 64) % 64;
    i1 = (i0 + 63) % 64;
    cur = *(unsigned short *)(p + 0x120 + i0 * 4);
    prev = *(unsigned short *)(p + 0x120 + i1 * 4);
    rel = prev & (cur ^ prev);
    prs = cur & (cur ^ prev);
    acc = 0;
    for (i = 0; i < 2; i++) {
        unsigned short j0 = (pos - (n + i) + 64) % 64;
        unsigned short j1 = (j0 + 63) % 64;
        unsigned short c = *(unsigned short *)(p + 0x120 + j0 * 4);
        unsigned short q = *(unsigned short *)(p + 0x120 + j1 * 4);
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
    case 7: return extra;
    case 8: return acc;
    }
    return 0;
}
