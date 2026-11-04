/* NON-MATCHING best attempt: best 83.2%: switch(local s) form; target schedules lw g_9bdb5c after both sw stores and loads g_1dfbedc/g_1d4d918 after sb g_1dfbed2, ours hoists loads; tried if-chain, comma-expr, volatile 5c, default:break */
#include "symbols.h"

extern char g_9bdb8c[];

/* FUN_00355740 0x355740, 368 bytes */
int FUN_00355740(void)
{
    int n;
    unsigned char s = g_1dfbed2;
    switch (s) {
    case 0:
        g_1dfbed2 = s + 1;
        break;
    case 1:
        n = g_9e9720 * 0x248;
        *(int *)(g_9bdb8c + n) = 0xE0;
        *(int *)((char *)g_9bdb88 + n) = 0x230;
        if ((*(int *)(g_9bdb5c + n) & 8) &&
            ((g_1dfbed2 = s + 1, g_1dfbedc |= 0x2000, (g_1d4d918 & 0x80) != 0) || (g_1d4d918 & 0x40000)))
            return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        break;
    case 2:
        if (g_1dfbedc == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    default:
        break;
    }
    return 0;
}
