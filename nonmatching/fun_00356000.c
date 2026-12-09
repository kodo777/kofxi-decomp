/* NON-MATCHING best attempt: best 93.4%: #pragma opt_propagation off (push/pop) stops the 0x300 fold: flags|=0x100; b2c=g_3d986b; h3a=-1; flags|=0x200 (and t=flags; t|=0x100; ...; flags=t|0x200) both 93.4%. Remaining: target computes ori t0,t0,0x100 right after the lw (in place) and hoists lui flags-hi before lui b2c/g_3d986b; ours does ori 0x100 after the sh h3a. Pointer p=&flags 89.3% (worse). Untried: other pragmas combined with opt_propagation off (opt_common_subs off, scheduling), volatile flags, int flags type, statement order of b2c/h3a vs ori */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int side_judgeMatchWinner(void);
extern unsigned char g_3d986b;

/* FUN_00356000 0x356000, 400 bytes */
#pragma push
#pragma opt_propagation off
int FUN_00356000(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        {
            unsigned char n = (*(unsigned char *)&g_challenge.step) + 1;
            g_challenge.flags |= 0x100;
            g_challenge.b2c = g_3d986b;
            g_challenge.h3a = -1;
            g_challenge.flags |= 0x200;
            (*(unsigned char *)&g_challenge.step) = n;
        }
        break;
    case 1:
        g_challenge.b08 = 1;
        (*(float *)&g_challenge.w04) = 600.0f;
        g_challenge.b0a = 12;
        g_challenge.flags |= 0x100;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 2:
        if (g_9e9738 == 0) {
            if (g_sceneId == 0x303) {
                float f = *(float *)&g_challenge.w04 - 0.016666668f;
                *(float *)&g_challenge.w04 = f;
                if (f < 0.0f) {
                    *(float *)&g_challenge.w04 = 0.0f;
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
#pragma pop

/* challenge_judgeExtendComboEitherMark 0x3561A0, 704 bytes */
