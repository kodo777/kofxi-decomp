/* NON-MATCHING best attempt: best 91.9%: state-0 flags store (sw ee4) still sinks below sb b0a. Parked phase 2 (3 attempts): seed + volatile b0a store as well (91.9%, unchanged: CW does not order volatile stores against each other here); plain s=step local + '#pragma opt_propagation off' (81.4%: gives the target's separate lui a0 for the flags store and fresh 'or' dest, but sb b0a then moves up above the flags lw); same pragma + volatile flags store + volatile b0a (81.4%, identical). Next idea: opt_propagation off with b0a store tied to step (e.g. computed together) or other pragma (opt_dead_assignments off / opt_common_subs off) on the pragma variant */
#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* FUN_003551e0 0x3551E0, 224 bytes */
int FUN_003551e0(void)
{
    unsigned char t;
    unsigned int u;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        u = g_challenge.flags;
        g_challenge.w24 = 0;
        (*(volatile unsigned int *)&g_challenge.flags) = u | 0x200000;
        g_challenge.b0a = 3;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == side_judgeMatchWinner()) {
                t = (*(volatile unsigned char *)&g_challenge.b0a) - 1;
                (*(volatile unsigned char *)&g_challenge.b0a) = t;
                return t == 0;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        break;
    }
    return 0;
}
