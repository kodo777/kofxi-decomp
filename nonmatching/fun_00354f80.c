/* NON-MATCHING best attempt: best 99.6%: only li t0,224 vs addiu a0,%lo(g_9bdb88) swapped in case 1; also tried int[0x92] row casts (local idx and direct g_9e9720 index, same 99.6%), struct {a;b} via single base (worse, one base reg) */
#include "symbols.h"

extern unsigned char g_1dfbf15, g_1dfbf16;
extern int g_9bdb8c;

/* FUN_00354f80 0x354F80, 304 bytes */
int FUN_00354f80(void)
{
    int s = g_1dfbed2;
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
        int *p = (int *)((char *)&g_9bdb8c + off);
        int *q = (int *)((char *)g_9bdb88 + off);
        *p = 224;
        *q = 560;
        if (g_1dfbedc & 8) {
            g_1dfbedc &= ~8;
            g_1dfbef4 = g_1dfbef4 + 1;
            if ((int)g_1dfbef4 >= 10) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    }
    return 0;
}
