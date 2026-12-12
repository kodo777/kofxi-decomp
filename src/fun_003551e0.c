#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* FUN_003551e0 0x3551E0, 224 bytes */
int FUN_003551e0(void)
{
    unsigned char t;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.flags |= 0x200000;
        g_challenge.w24 = 0;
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
