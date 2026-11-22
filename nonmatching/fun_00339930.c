/* NON-MATCHING best attempt: best 89.7%: 818 store duplicated in both branches (matches delay slot b); remaining diff is scheduler order/regs of the 11-byte copy block; tried sequential, m2c (target) store order (84.6%), mixed orders, struct assignment *(PracticeOpts*)&g_1dde868 = g_practice (emits a byte loop, much worse), g_1dde8f0 = 0 first in else + sequential (89.6%, regs a3/a4 vs t0/a2); target stores in triples 1,3,2 / 4,6,5 / 7,9,8 with loads one-behind */
#include "symbols.h"

/* FUN_00339930 0x339930, 272 bytes */
void FUN_00339930(int arg)
{
    if (arg != 0) {
        g_1dde8f0 = 12;
        g_1dde818 = 0;
    } else {
        g_1dde8f0 = 0;
        g_1dde868 = g_practice.o0;
        g_1dde869 = g_practice.o1;
        g_1dde86a = g_practice.o2;
        g_1dde86b = g_practice.o3;
        g_1dde86c = g_practice.o4;
        g_1dde86d = g_practice.o5;
        g_1dde86e = g_practice.o6;
        g_1dde86f = g_practice.o7;
        g_1dde870 = g_practice.o8;
        g_1dde871 = g_practice.o9;
        g_1dde872 = g_practice.oA;
        g_1dde818 = 0;
    }
    FUN_0033ba10();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
