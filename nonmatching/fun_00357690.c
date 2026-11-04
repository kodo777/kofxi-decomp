/* NON-MATCHING best attempt: best 93.9%: needs volatile g_1dfbed2 + ee4|= first; remaining diff: lbu g_1dfbed2/addiu hoisted above sh zero in case 0, and case1 li 0x230 / addiu g_9bdb8c ordering (g_9bdb88 struct is short-typed, used cast). Tried volatile f0c, ++ vs +=1, if-chain vs switch */
#include "symbols.h"
typedef struct { int v; char pad[0x244]; } T;
extern T g_9bdb8c[];
int FUN_00357690(void) {
    int i;
    switch (g_1dfbed2) {
    case 0:
        g_1dfbee4 |= 0x100000;
        g_1dfbee8 = 9;
        g_1dfbf0a = 2;
        g_1dfbf14 = 0xF;
        g_1dfbf0c[g_9e9720] = 0;
        g_1dfbed2++;
        break;
    case 1:
        i = g_9e9720 ^ 1;
        ((T*)g_9bdb88)[i].v = 0x230;
        g_9bdb8c[i].v = 0xE0;
        if (g_1d4d918 & 0x40000) return 1;
        if (g_1d4d918 & 0x80) return 2;
        break;
    }
    return 0;
}
