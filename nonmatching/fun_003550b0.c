/* NON-MATCHING best attempt: best 90.6%: same size; remaining diffs: li 0xe0/addiu hi order in case 1 (scheduling) and tail of 2nd return-2 test (target bnezl/beqz+nop vs ours beqzl). Tried switch w/ local s, ||, break/else, return variants */
#include "symbols.h"

extern int g_9bdb8c;
extern unsigned char g_1dfbf15, g_1dfbf16;

int FUN_003550b0(void) {
    unsigned char s = g_1dfbed2;
    switch (s) {
    case 0:
        g_1dfbf15 = 7;
        g_1dfbf16 = 4;
        g_1dfbed9 = 10;
        g_1dfbef4 = 0;
        g_1dfbed2 = s + 1;
        break;
    case 1: {
        int off = g_9e9720 * 0x248;
        unsigned f;
        *(int *)((char *)&g_9bdb8c + off) = 0xE0;
        *(int *)((char *)g_9bdb88 + off) = 0x230;
        f = g_1dfbedc;
        if (f & 4) {
            g_1dfbedc = f & ~4;
            g_1dfbef4 = g_1dfbef4 + 1;
            if ((int)g_1dfbef4 >= 10) {
                return 1;
            }
        }
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        } else {
            break;
        }
    }
    default:
        break;
    }
    return 0;
}
