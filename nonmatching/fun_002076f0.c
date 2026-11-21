/* NON-MATCHING best attempt: best 92.6%: parked retry (3 attempts): tail 'r=1; if ((r << (a-33)) & (g_9bec80 & 0x3fff)) return r; return 0;' FIXES the size (92 bytes) and gives beqzl+move v0,zero (80.9% only because li v0,1/sllv are scheduled after lui/lhu/andi and the lhu goes to a0/v0 not v1). slti a0,41 still lands in v0 instead of at in every form. Worse: r=1 before the a>=41 test (88.9%). Untried: that tail form with the mask in a temp loaded before r=1, unsigned short mask temp, goto single exit */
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
    if ((r << (a - 33)) & (g_9bec80 & 0x3fff)) {
        return r;
    }
    return 0;
}
