/* NON-MATCHING best attempt: best 90.2%: case 0 schedule differs (target stores g_1dfbf0c[] then reloads g_1dfbed2 for ++ with sb in b delay slot; ours hoists ++ above). Tried switch/if-chain, case order, volatile g_1dfbed2/g_1dfbf0c, return vs break, > 37 vs >= 38 */
#include "symbols.h"
#include "scene.h"

extern volatile unsigned char g_1dfbed2;
extern unsigned char g_1dfbf00;
extern short g_1dfbf02;
extern short g_1dfbf0a;
extern volatile short g_1dfbf0c[];
extern int FUN_003114d0(int);

/* FUN_003568c0 0x3568C0 */
int FUN_003568c0(void)
{
    short *p;

    switch (g_1dfbed2) {
    case 0:
        g_1dfbf00 = 1;
        g_1dfbf0a = 10;
        g_1dfbf0c[g_9e9720 ^ 1] = 37;
        g_1dfbed2 += 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0(1)) {
                g_1dfbf02 = 0x1000;
                return 1;
            }
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 2;
        }
        if (g_9e9738 == 0) {
            if ((g_9bda70 & 0xF) == 0) {
                p = (short *)((char *)&g_sides[0].member[0].s08 + (g_9e9720 ^ 1) * 0x248);
                *p += 1;
            }
            p = (short *)((char *)&g_sides[0].member[0].s08 + (g_9e9720 ^ 1) * 0x248);
            if (*p > 37) {
                *p = 37;
            }
        }
        break;
    }
    return 0;
}
