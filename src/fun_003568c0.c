#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_judgeMatchWinner(int);

/* challenge_judgeWinFoeRegen 0x3568C0 */
/* desc: Challenge step handler where the opponent's health slowly refills up to 37 and a win grants unlock mask 0x1000. */
int challenge_judgeWinFoeRegen(void)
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
            if (g_9e9720 == side_judgeMatchWinner(1)) {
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
