/* NON-MATCHING best attempt: best 90.8%: case 1 store/load scheduling differs (target stores 8c,88 then loads 5c, nop delay slot; ours hoists load, likely-branch on final return 0); tried switch/if forms, st reuse, volatile casts, break vs return */
#include "symbols.h"

extern unsigned short g_9bdb74[], g_9bdb76[];
extern int g_9bdb8c[];

/* FUN_003555c0 0x3555C0, 384 bytes */
int FUN_003555c0(void)
{
    int idx;
    int n;
    unsigned char st = g_1dfbed2;

    switch (st) {
    case 0:
        g_1dfbed9 = 5;
        g_1dfbed2 = st + 1;
        g_1dfbef4 = 0;
        break;
    default:
        return 0;
    case 1:
        idx = g_9e9720 * 0x248;
        *(volatile int *)((char *)g_9bdb8c + idx) = 0xE0;
        *(volatile int *)((char *)g_9bdb88 + idx) = 0x230;
        if (*(volatile int *)(g_9bdb5c + idx) & 0x100) {
            g_1dfbedc |= 0x20;
            n = g_1dfbef4 + 1;
            g_1dfbef4 = n;
            if (n >= 5) {
                g_1dfbed2 = st + 1;
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            g_1dfbed2 = g_1dfbed2 + 1;
            return 2;
        }
        if (*(unsigned short *)((char *)g_9bdb74 + idx) + *(unsigned short *)((char *)g_9bdb76 + idx) >= 2) {
            g_1dfbed2 = g_1dfbed2 + 1;
            return 2;
        }
        break;
    }
    return 0;
}
