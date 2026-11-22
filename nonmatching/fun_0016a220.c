/* NON-MATCHING best attempt: best 88.0%: reversed compare 'if (*t <= i) return 0;' gives slt at (was v1, +0.2%); i/n still swapped (target i v1, n a0), a2=0 and D_9B48C0 lo/addu still scheduled differently. Tried this pass: separate n=*t local (no change), struct views Rec[0x22e]/Tbl{n,off[]} (sra instead of srl, worse). Earlier: if-body form (85%), early return, local p, inline compare. Register-only: permuter candidate */
#include "symbols.h"

extern unsigned char D_9B48C0[];
extern unsigned short *FUN_0018d700(void);
extern int FUN_0016a310(int a0, int idx, unsigned short flags, int x);
extern void FUN_0016a3d0(void *dst, void *src, int z);

int FUN_0016a220(int a0, int a1, unsigned short a2, int a3)
{
    unsigned short *t;
    unsigned short *p;
    int i;

    if (a1 < 0x23) {
        FUN_0016a310(a0, a1, a2 & 0x3f00, a3);
        return 0;
    }
    t = FUN_0018d700();
    i = a1 - 0x23;
    if (*t <= i)
        return 0;
    p = t + (unsigned short)((unsigned)t[i + 1] >> 1);
    FUN_0016a3d0(D_9B48C0 + a0 * 0x22e, p, 0);
    FUN_0016a310(a0, 0, a2 & 0x3f00, a3);
    return 0;
}
