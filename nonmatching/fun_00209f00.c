/* NON-MATCHING best attempt: best 90.8%: target builds address in a0 (lui+addiu, 0-offset lhu/sh/lhu); ours folds offset into lui base or uses v1. Tried plain/volatile global, volatile ptr, array elem, const-cast ptr */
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
