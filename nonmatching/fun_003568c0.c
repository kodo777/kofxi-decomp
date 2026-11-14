/* NON-MATCHING best attempt: best 90.2%: case 0 schedule differs (target stores ((volatile short *)&g_challenge.perSide[0])[] then reloads g_challenge.step for ++ with sb in b delay slot; ours hoists ++ above). Tried switch/if-chain, case order, volatile g_challenge.step/((volatile short *)&g_challenge.perSide[0]), return vs break, > 37 vs >= 38 */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int FUN_003114d0(int);

/* FUN_003568c0 0x3568C0 */
int FUN_003568c0(void)
{
    short *p;

    switch (g_challenge.step) {
    case 0:
        g_challenge.b30 = 1;
        g_challenge.h3a = 10;
        ((volatile short *)&g_challenge.perSide[0])[g_9e9720 ^ 1] = 37;
        g_challenge.step += 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == FUN_003114d0(1)) {
                (*(short *)&g_challenge.h32) = 0x1000;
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
