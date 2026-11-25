/* NON-MATCHING best attempt: best 99.6%: #pragma push/opt_dead_assignments off/pop around the function + shift temp 's = r << (a-33); if (s & (g_9bec80 & 0x3fff)) return r; return 0;' fixes the and operand order (99.1% -> 99.6%; swapping the C operands of & did nothing). Only diff left: slti a0,41 (and its bnezl) uses v0 instead of at (v0 held 255 for the bnel just before). Untried: nested if (a != 255) form under the pragma, a > 40, goto single exit, permuter (register-only diff) */
#include "symbols.h"

/* FUN_002076f0 0x2076F0, 96 bytes */
#pragma push
#pragma opt_dead_assignments off
int FUN_002076f0(int a)
{
    int r;
    int s;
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
    s = r << (a - 33);
    if (s & (g_9bec80 & 0x3fff)) {
        return r;
    }
    return 0;
}
#pragma pop
