/* NON-MATCHING best attempt: best 89.7%: 818 store duplicated in both branches (matches delay slot b); remaining diff is scheduler order/regs of the 11-byte copy block (a3/t0 vs a4); tried sequential, m2c order, mixed orders; target interleaves loads one-behind */
#include "symbols.h"

/* FUN_00339930 0x339930, 272 bytes */
void FUN_00339930(int arg)
{
    if (arg != 0) {
        g_1dde8f0 = 12;
        g_1dde818 = 0;
    } else {
        g_1dde868 = g_practice.o0;
        g_1dde869 = g_9cb241;
        g_1dde86a = g_9cb242;
        g_1dde86b = g_9cb243;
        g_1dde86c = g_9cb244;
        g_1dde86d = g_9cb245;
        g_1dde86e = g_9cb246;
        g_1dde86f = g_9cb247;
        g_1dde870 = g_9cb248;
        g_1dde871 = g_9cb249;
        g_1dde8f0 = 0;
        g_1dde872 = g_9cb24a;
        g_1dde818 = 0;
    }
    FUN_0033ba10();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
