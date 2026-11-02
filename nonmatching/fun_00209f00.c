/* NON-MATCHING best attempt: best 90.8% (retry got 87.6%): target builds &g in a0 (lui+addiu) and uses 0(a0) for lhu/sh/lhu; CW propagates the constant address into every access. Retry also tried: non-volatile ptr local to extern symbol (81.4%), volatile ptr to extern symbol, struct{volatile u16} array [0] via ptr (87.6%). Untried: ptr passed from a non-inlined helper/param, address taken in another function, different -O level for this file */
#include "symbols.h"

extern void FUN_00209f40(void);
extern void FUN_002099d0(void (*fn)(void));

/* FUN_00209f00 0x209F00, 64 bytes */
void FUN_00209f00(void)
{
    volatile unsigned short *p = (volatile unsigned short *)0x1DFBE92;
    *p -= 1;
    if (*p == 0) {
        FUN_002099d0(FUN_00209f40);
    }
}
