/* NON-MATCHING best attempt: best 70.8%: target keeps &g_1dfbe90 in a0 (lui/addiu before lhu), slt into v0 + bnezl with sh in delay slot, else-call (FUN_00344d70) laid out first; tried then/else order, +=1, explicit pointer local (64.5%), none gave a0 pointer plus bnezl */
#include "symbols.h"

extern int g_1de42f8;
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00344ca0(void);
extern void FUN_00344d70(void);

/* FUN_00344d10 0x344D10, 96 bytes */
void FUN_00344d10(void)
{
    int v = g_1dfbe90 + 1;
    if (v >= g_1de42f8) {
        FUN_002099d0(FUN_00344d70);
    } else {
        g_1dfbe90 = v;
        FUN_002099d0(FUN_00344ca0);
        FUN_00344ca0();
    }
}
