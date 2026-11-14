/* NON-MATCHING best attempt: best 81.4%: only state-0 store/load scheduling differs (target: lw ee4 hoisted above sw ef4, then or, sw ee4, sb eda, sb ed2); tried |= order, temp for ee4, volatile ef4, if/else vs switch */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);

/* FUN_003551e0 0x3551E0, 224 bytes */
int FUN_003551e0(void)
{
    unsigned char t;
    int u;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        u = (*(int *)&g_challenge.flags);
        (*(int *)&g_challenge.w24) = 0;
        (*(int *)&g_challenge.flags) = u | 0x200000;
        (*(volatile unsigned char *)&g_challenge.b0a) = 3;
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
