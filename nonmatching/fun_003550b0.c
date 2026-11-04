/* NON-MATCHING best attempt: best 99.6%: only diff is li t0,0xe0 vs addiu a0,%lo(g_9bdb88) order in case 1 (scheduling). Fixed tail branch with '(pad&0x80) || (pad&0x40000)' return 2. Tried off local vs inline g_9e9720*0x248, default return 0 (worse). Next: struct array type for 9bdb88 (w@0,h@4), store order swap, value temps */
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
        unsigned f;
        *(int *)((char *)&g_9bdb8c + g_9e9720 * 0x248) = 0xE0;
        *(int *)((char *)g_9bdb88 + g_9e9720 * 0x248) = 0x230;
        f = g_1dfbedc;
        if (f & 4) {
            g_1dfbedc = f & ~4;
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
    default:
        break;
    }
    return 0;
}
