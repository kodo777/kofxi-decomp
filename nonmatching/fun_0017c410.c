/* NON-MATCHING best attempt: retry: 99.5%: only slt/slti dest is v1 in ours vs at in target (bnezl at / bnez at). Tried (run 1) if-chain, p/q pointer increments, a>=thr; (run 2) for+break (if becomes beqz at but loop test stays v1, 89%), do-while+return (99.5%, same), goto loop (98%, still v1, ternary flips). Sibling FUN_0017c330 (unmatched) shows the same at pattern; matched FUN_0017c0a0 gets at only for if(call()<10), v1 for loop tests. Untried: compare against a local copy of thr, unsigned/int param types, separate pointer vars per table */
#include "symbols.h"

/* FUN_0017c410 0x17C410, 176 bytes */
int FUN_0017c410(unsigned short a)
{
    int i;
    switch (g_gameMode) {
    case 1:
    case 3:
    case 5:
    case 7:
    case 13:
        return 10;
    }
    for (i = 0; i < 10; i++) {
        Ent12 *t = (g_gameMode == 6) ? &g_92ec50[i] : &g_92ecd0[i];
        if (a >= t->thr)
            return i;
    }
    return 10;
}
