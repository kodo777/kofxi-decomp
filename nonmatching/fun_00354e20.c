/* NON-MATCHING best attempt: best 99.4%: li a3,0xe0 vs addiu a0 lo(g_9bdb88) swapped (rows 8/9), rest identical (t0/a4 alias). Callee is FUN_003114d0(void) (no args; a0-a3 are just the store temps). Also tried: void-call with direct stores, inline static setSize helper, 2-D array indexing, byte-offset casts - all same swap. Candidate for permuter. */
#include "symbols.h"

extern int FUN_003114d0(void);
extern int g_9bdb8c[];
extern short g_1dfbf02;

/* FUN_00354e20 0x354E20, 176 bytes */
int FUN_00354e20(void)
{
    unsigned char i = g_9e9720;
    *(int *)((char *)g_9bdb8c + i * 0x248) = 0xE0;
    *(int *)((char *)g_9bdb88 + i * 0x248) = 0x230;
    if (g_1d4d918 & 0x80) {
        if (i == FUN_003114d0()) {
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
