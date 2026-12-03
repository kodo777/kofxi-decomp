#include "symbols.h"
#include "challenge.h"

extern unsigned char *side_getPointActorByIndex(int idx);

/* challenge_judgeComboKoHp59 0x357420, 432 bytes */
/* desc: Challenge step handler that holds the opponent's health at 0x59 outside combos and clears when the opponent is knocked
 * out. */
int challenge_judgeComboKoHp59(void)
{
    switch (g_challenge.step) {
    case 0:
        *((volatile unsigned char *)&g_challenge + 0x30) = 1;
        g_challenge.w18 |= 2;
        g_challenge.flags |= 0x01000000;
        g_challenge.perSide[g_9e9720 ^ 1] = 0x59;
        g_challenge.perSide[g_9e9720] = 0x21;
        g_challenge.step += 1;
        break;
    case 1:
        if (side_getPointActorByIndex(g_9e9720 ^ 1)[0x4f0] & 0x80) {
            return 1;
        }
        {
            int side = g_9e9720;
            int o = (side ^ 1) * 0x248;
            int m = *((unsigned char *)&g_sides[0].b03 + o);
            int me = side * 0x248;
            if (*((unsigned char *)&g_sides[0].b07 + me) == 0) {
                *(short *)((m << 5) + ((char *)&g_sides[0].member[0].s08 + o)) = 0x59;
            }
            *(int *)((char *)&g_sides[0].i38 + me) = 560;
            *(int *)((char *)&g_sides[0].i3c + me) = 224;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    return 0;
}
