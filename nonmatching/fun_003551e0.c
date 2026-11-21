/* NON-MATCHING best attempt: best 91.9%: state-0 flags store (sw ee4) still sinks below sb b0a; target also uses a separate lui a0 for the flags store, which hints at a distinct address expression. Tried (parked tier, 3 attempts): plain members + step in local like FUN_003550b0 (76.0%), volatile |= on flags plus volatile b0a (81.4%: CW moved the volatile b0a store above the volatile flags load), u=flags load + volatile flags store + plain b0a (91.9%, same as seed) */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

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
            if (g_9e9720 == FUN_003114d0()) {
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
