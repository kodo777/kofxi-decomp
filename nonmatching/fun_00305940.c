/* NON-MATCHING best attempt: best 64.9%: branch layout SOLVED - if(g_gameMode==8){g_9e9738=0; g_9bea22&=~9; g_9bea2e&=~9;} else {same but '= x & 0xFFF6' / '(unsigned short)(x & 0xFFF6)'}: making the two bodies differ textually (~9 vs 0xFFF6) stops CW merging them and gives bne + fallthrough + b, same size 148. Identical bodies (also with a dead differing local, or two distinct static inline helpers taking the loaded values as args) get merged to 76 bytes (38.8%). Remaining diff is scheduling in each body: target loads both shorts first (a3,a2), then sb zero, then andi v1/sh twice; ours interleaves sb/and/sh after each load. Next: try lvalue forms that keep both loads ahead of the stores (temps declared at function scope, store order, volatile on g_9e9738 only). */
/* NON-MATCHING best attempt: identical if/else branches get merged by CW (-O4,p); switch variant keeps both bodies but emits beq/b instead of bne fallthrough and different scheduling. Tried if/else, volatile read, inline helper, switch, locals. */
#include "symbols.h"

/* FUN_00305940 0x305940, 160 bytes */
void FUN_00305940(void)
{
    FUN_001a3180();
    if (g_gameMode == 8) {
        g_9e9738 = 0;
        g_9bea22 &= ~9;
        g_9bea2e &= ~9;
    } else {
        g_9e9738 = 0;
        g_9bea22 = g_9bea22 & 0xFFF6;
        g_9bea2e = (unsigned short)(g_9bea2e & 0xFFF6);
    }
}
