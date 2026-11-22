/* NON-MATCHING best attempt: best 90.0%: -4.0f+20.0f still folded to 16.0 by CW; tried float local off, static const float pair, int local off=20, (float)-4.0 cast - none stop the fold. Fixed: first branch beqzl->epilogue is 'if (!(g_9bda70 & 0x40)) return;' (in nonmatching header). Branch 1 add.s regs differ (target f1=load, f0=20.0). */
/* NON-MATCHING best attempt: target adds -4.0f+20.0f at runtime (lui c080/41a0 + add.s) but CW folds to 16.0 (MATCHING-TIPS "Open: float constant folding").
 * Fold not stopped by: float local off=20.0f, static const float pair, int local off=20 (int->float), (float)-4.0 double cast.
 * Found: first branch's `beqzl ... ld ra` = `if (!(g_9bda70 & 0x40)) return;` (fixed here). Remaining: fold + add.s operand regs in branch 1 (target f1=load,f0=20.0). */
#include "symbols.h"

extern float g_363730[];
extern float g_363740[];
extern int g_363750[];
extern char s_366150[];
extern char s_366148[];
extern void FUN_00175160(int, float, float);
extern void FUN_001754e0(int, float, float);

void FUN_00174f40()
{
    int i;
    float x, y;

    for (i = 0; i < g_9bdaa0; i++) {
        int bit = 1 << i;
        if (g_9bdad8 & bit) {
            if (!(g_9bdb10 & bit)) {
                if (!(g_9bda70 & 0x40)) {
                    return;
                }
                x = g_363730[i * 2];
                y = g_363730[i * 2 + 1] + 20.0f;
                FUN_001788c0(x, y, 17.0f, 512.0f, s_366150, g_9bd538, 0, 1, -1, 0);
            }
        } else if (g_363750[g_9bdab8[i]] != 255) {
            if (g_9bdaf0 == 0 && (g_9bda70 & 0x40)) {
                x = g_363740[i];
                y = (float)-4.0 + 20.0f;
                FUN_001788c0(x - 28.0f, y, 17.0f, 512.0f, s_366148, g_9bd538, 0, 1, -1, 0);
            }
            if (g_9bdaf0 & bit) {
                FUN_00175160(i, x, y);
            } else if (g_9bdaf0 & (bit * 4)) {
                FUN_001754e0(i, x, y);
            }
        }
    }
}
