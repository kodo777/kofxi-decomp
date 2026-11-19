/* NON-MATCHING best attempt: best 97.7%: head reg alloc (n/idx/tbl v1/a0/a1 vs a1/v1/a0), bnez vs bnezl+move v0,zero; tried unsigned short param, early return (86.2%, beqzl+b), *p++ form (79.8%); parked retry: if(n<idx) v=0 else (beqzl at+b), v declared first + idx<=n (s1 spill), struct {n; e[][4]} row (84.5%), n/tbl assigned after decl (85.5%), return v inside loop (87.3%, beql+b); register-allocation candidate for permuter */
#include "symbols.h"

extern unsigned short *FUN_00153340(int idx);
extern float FUN_0019f230(void);

/* FUN_00153370 0x153370, 176 bytes */
unsigned short FUN_00153370(unsigned short idx)
{
    unsigned short *p = FUN_00153340(0);
    unsigned short n = p[0];
    unsigned short *tbl = p + 1;
    int i;
    int k;
    unsigned short v = 0;

    if (n >= idx) {
        tbl += idx * 4;
        k = (short)(int)(4.0f * FUN_0019f230());
        for (i = 0; i < 4; i++, k++) {
            v = tbl[k % 4];
            if (v != 0xffff) {
                break;
            }
        }
    }
    return v;
}
