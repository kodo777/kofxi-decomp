#include "symbols.h"
#include "challenge.h"

/* challenge_judgeSurvive15Hp0 0x356B80, 160 bytes */
/* desc: Challenge step handler with h3a = 15 and player per-side value 0 that clears on time over and fails on KO. */
int challenge_judgeSurvive15Hp0(void)
{
    switch (g_challenge.step) {
    case 0:
        g_challenge.h3a = 15;
        g_challenge.perSide[g_9e9720] = 0;
        g_challenge.step = g_challenge.step + 1;
        break;
    case 1:
        if (g_1d4d918 & 0x80) {
            return 2;
        }
        if (g_1d4d918 & 0x40000) {
            return 1;
        }
        break;
    }
    return 0;
}
