/* NON-MATCHING best attempt: best 92.6%: early-return chain, ours 96B vs 92B; target uses slti into at and ends with beqzl+move v0,zero (delay-slot fill, no nop); tried if/else chain, single result var, ternary/!=0 return, r<<shift. None reproduced the at/beqzl form */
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
