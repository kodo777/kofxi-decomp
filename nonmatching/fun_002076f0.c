/* NON-MATCHING best attempt: best 92.6%: retry tried merged a<33||a==255 + ternary ?1:0 tail and r=1; (r<<n)&m ? r : 0 tail; both give sltu v0,zero,v0 (bool conversion) instead of beqzl+move v0,zero, and slti still goes to v0 not at. Untried: goto/single-exit with r live across the 255 compare, unsigned short temp for mask, char return type */
#include "symbols.h"

/* FUN_002076f0 0x2076F0, 96 bytes */
int FUN_002076f0(int a)
{
    int r;
    if (a < 33) {
        return 1;
    }
    if (a == 255) {
        return 1;
    }
    if (a >= 41) {
        a -= 1;
    }
    r = 1;
    if (!((1 << (a - 33)) & (g_9bec80 & 0x3fff))) {
        r = 0;
    }
    return r;
}
