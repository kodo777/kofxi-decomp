#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);
extern unsigned char g_3d986b;

/* the lesson's time left in seconds: a float in Challenge.w04 */
#define CH_TIME (*(float *)&g_challenge.w04)
/* the step, not volatile here: read once for the switch as in the original */
#define CH_STEP (*(unsigned char *)&g_challenge.step)

/* FUN_00356000 0x356000, 416 bytes */
/* desc: Lesson state machine: set up the conditions, start a 600-second count and 12 rounds, then count down per frame in scene 0x303;
 * returns 1 when the 12 rounds are won, 2 on time out or a lost round, else 0. */
int FUN_00356000(void)
{
    switch (CH_STEP) {
    case 0:
        g_challenge.flags |= 0x100;
        g_challenge.flags |= 0x200;
        g_challenge.b2c = g_3d986b;
        g_challenge.h3a = -1;
        CH_STEP++;
        break;
    case 1:
        g_challenge.b08 = 1;
        CH_TIME = 600.0f;
        g_challenge.b0a = 12;
        g_challenge.flags |= 0x100;
        CH_STEP++;
        break;
    case 2:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                CH_TIME -= 1.0f / 60.0f;
                if (CH_TIME < 0.0f) {
                    CH_TIME = 0.0f;
                    return 2;
                }
            }
            if (g_1d4d918 & 0x80) {
                if (g_9e9720 == side_judgeMatchWinner()) {
                    if (--g_challenge.b0a == 0) {
                        g_challenge.h32 = 0x80;
                        return 1;
                    }
                    return 0;
                }
                return 2;
            }
        }
        break;
    }
    return 0;
}
