/* NON-MATCHING best attempt: Target: lb g; if(g==1){v0=1;dsll32/dsra32 24 sign-extend} else if(g==0) 0 else -1. Compiler folds the char cast of 1 or turns ladder into sltu/dsubu; switch gives different branch order. Tried if-chains, switch, signed char local, casts (best 63%). */
#include "symbols.h"

/* FUN_0019c100 0x19C100, 48 bytes */
long FUN_0019c100(void)
{
    signed char one = 1;
    if (g_9bd4f8 == one) {
        return one;
    }
    if (g_9bd4f8 == 0) {
        return 0;
    }
    return -1;
}
