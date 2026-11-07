/* NON-MATCHING best attempt: best 71.5%: prologue/hoisted srl arg matches; the r==2/1/0 dispatch differs (target tests 2,1,0 in order with return 1 at tail and p->0x23c reloaded per branch; switch/if-chain/return-in-case variants tried, 65-71%) */
#include "symbols.h"

extern char *FUN_0018a010(int);
extern int FUN_00183570(char *, int);
extern int FUN_0013e280(int, int);

/* FUN_0013c5a0 0x13C5A0, 208 bytes */
int FUN_0013c5a0(char *p)
{
    char *q = FUN_0018a010(*(int *)(p + 220));
    int r;
    unsigned int v;
    if (q == 0) {
        return 0;
    }
    v = (*(unsigned int *)(q + 220) & 0xc) >> 2;
    if (*(int *)(p + 572) & 0x800) {
        return 0;
    }
    if (FUN_00183570(p, v) == 0) {
        return 0;
    }
    r = FUN_0013e280(2, 3);
    if (r == 2) {
        *(int *)(p + 572) &= ~0x400;
        return 0;
    }
    if (r == 1) {
        *(int *)(p + 572) |= 0x400;
    } else if (r == 0) {
        *(int *)(p + 572) &= ~0x400;
    }
    return 1;
}
