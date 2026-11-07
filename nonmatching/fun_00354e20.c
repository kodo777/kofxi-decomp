/* NON-MATCHING best attempt: best 99.4%: only li a3,0xe0 vs addiu a0 lo(g_9bdb88) scheduling order differs (rows 8/9); tried decl order of p/q, a/b constant locals, store order, 4-arg call prototype */
#include "symbols.h"

extern int FUN_003114d0();
extern int g_9bdb8c[];
extern short g_1dfbf02;

/* FUN_00354e20 0x354E20, 176 bytes */
int FUN_00354e20(void)
{
    int i = g_9e9720;
    int *q = g_9bdb8c + i * 0x92;
    int a = 0xE0;
    int *p = (int *)g_9bdb88 + i * 0x92;
    int b = 0x230;
    *q = a;
    *p = b;
    if (g_1d4d918 & 0x80) {
        if (i == FUN_003114d0(p, b, q, a)) {
            g_1dfbf02 = 0x20;
            return 1;
        }
        return 2;
    }
    if (g_1d4d918 & 0x40000) {
        return 2;
    }
    return 0;
}
