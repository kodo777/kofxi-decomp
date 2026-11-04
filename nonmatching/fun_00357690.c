/* NON-MATCHING best attempt: best 93.9%: case-0 lbu g_1dfbed2/addiu hoisted above sh f0c store; case-1 li 0x230 vs addiu g_9bdb8c order. Retry also tried: volatile-cast store to g_1dfbf0c (no change), T* local for g_9bdb88 (no change), reordering f0c store before f14 and 9bdb8c store before 9bdb88 (worse). Untried: struct base covering ed2..f0c, shared T struct for 88/8c */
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
