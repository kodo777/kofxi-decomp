/* NON-MATCHING best attempt: best 94.1%: switch on local s, case0 g=s+1 break, no default, single trailing return 0 fixes all tails (now 4 bytes short); remaining diff only in case1/case2 prologue: 9bdb88/9bdb8c lui/reg alloc swapped (ours a1/v1 swapped), sw 0x230 sunk into beqz delay slot instead of before lw 9bdb5c, so the a&8 test is beqz+bnezl instead of beqzl+bnez. Tried S248 stride-struct indexing (worse; also needs local s) */
#include "symbols.h"

extern char g_9bdb8c[];

/* FUN_00356c20 0x356C20, 496 bytes */
int FUN_00356c20(void)
{
    unsigned char s = g_1dfbed2;
    switch (s) {
    case 0:
        g_1dfbed2 = s + 1;
        break;
    case 1: {
        int o = g_9e9720 * 0x248;
        unsigned a;
        *(int *)((char *)g_9bdb88 + o) = 0x230;
        *(int *)(g_9bdb8c + o) = 0xE0;
        a = *(unsigned *)(g_9bdb5c + o);
        if ((a & 8) && !(g_1dfbee0 & 0x4000)) {
            g_1dfbee0 |= 0x2000;
        }
        if ((a & 0x10) && (g_1dfbee0 & 0x2000)) {
            g_1dfbedc |= 0x4000;
            g_1dfbed2 = g_1dfbed2 + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    case 2: {
        int o = g_9e9720 * 0x248;
        *(int *)((char *)g_9bdb88 + o) = 0x230;
        *(int *)(g_9bdb8c + o) = 0xE0;
        if (g_1dfbee0 == 0) {
            return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
