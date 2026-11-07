/* NON-MATCHING best attempt: best 99.4%: li a3,0xe0 vs addiu a0 lo(g_9bdb88) order swapped (rows 8/9), same as sibling 0x354e20; tried pointer locals, 4-arg callee, store order */
#include "symbols.h"

extern int FUN_003114d0(int *, int, int *, int);
extern int g_9bdb8c[];
extern short g_1dfbf02;

/* FUN_00354ed0 0x354ED0, 176 bytes */
int FUN_00354ed0(void)
{
    unsigned char i = g_9e9720;
    int *a = (int *)((char *)g_9bdb8c + i * 0x248);
    int *b = (int *)((char *)g_9bdb88 + i * 0x248);
    *a = 0xE0;
    *b = 0x230;
    if (g_1d4d918 & 0x80) {
        if (i == FUN_003114d0(b, 0x230, a, 0xE0)) {
            g_1dfbf02 = 0x40;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
