#include "symbols.h"
#include "challenge.h"

extern unsigned char *side_getPointActorByIndex(int i);

/* challenge_judgeWinFoeBoostByChara 0x3571F0, 416 bytes */
/* desc: Challenge handler that gives the opponent flag effects chosen by its character value and fills its gauges. */
void challenge_judgeWinFoeBoostByChara(void)
{
    unsigned char st = (*(unsigned char *)&g_challenge.step);
    unsigned char *o;
    unsigned char k;

    switch (st) {
    case 0:
        (*(unsigned char *)&g_challenge.step) = st + 1;
        break;
    case 1:
        if (g_sceneId == 0x303)
            (*(unsigned char *)&g_challenge.step) = st + 1;
        break;
    case 2:
        o = side_getPointActorByIndex(g_9e9720 ^ 1);
        k = g_sides[g_9e9720 ^ 1].member[g_sides[g_9e9720 ^ 1].b03].m01;
        if (k == 4) {
            if (o[0xF7] == 0) {
                obj_dispatchFlagHandlers((int *)o, 8);
                (*(int *)&g_challenge.w18) = 10;
                (*(int *)&g_challenge.w24) = 2;
            }
        } else if (k == 2) {
            if (o[0xF7] == 0)
                obj_dispatchFlagHandlers((int *)o, 0x5000000);
        } else {
            if (o[0xF7] == 0) {
                obj_dispatchFlagHandlers((int *)o, 2);
                (*(int *)&g_challenge.w18) = 0;
            }
        }
        g_sides[g_9e9720 ^ 1].i38 = 560;
        g_sides[g_9e9720 ^ 1].i3c = 224;
        break;
    }
    challenge_checkMatchResult();
}
