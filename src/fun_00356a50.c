#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);

/* challenge_judgeTenWinsTimed 0x356A50, 304 bytes */
/* desc: Challenge step handler that requires 10 wins before a 420-second countdown runs out. */
int challenge_judgeTenWinsTimed(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.h3a = -1;
        (*(volatile unsigned char *)&g_challenge.b08) = 1;
        (*(float *)&g_challenge.w04) = 420.0f;
        (*(volatile unsigned char *)&g_challenge.b0a) = 10;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                (*(float *)&g_challenge.w04) = (*(float *)&g_challenge.w04) - 0.016666668f;
                if ((*(float *)&g_challenge.w04) < 0.0f) {
                    (*(float *)&g_challenge.w04) = 0.0f;
                    return 2;
                }
            }
            if (g_1d4d918 & 0x80) {
                unsigned char t;
                if (g_9e9720 == side_judgeMatchWinner()) {
                    t = (*(volatile unsigned char *)&g_challenge.b0a) - 1;
                    (*(volatile unsigned char *)&g_challenge.b0a) = t;
                    return t == 0;
                }
                return 2;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}
