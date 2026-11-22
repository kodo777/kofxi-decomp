/* NON-MATCHING best attempt: best 97.7%: case -2 as if (g != 0) { call } else { g = 1; continue; } fixed beqzl polarity (88.9->97.7). Remaining: case -1 call has addiu a1 before li a0 in target; target -2 then-branch hops through an extra 'b end; nop' at 0x2ff610 (stray nop at 0x60c), so the default's lui a1 lands in the dispatch b delay slot. Tried: return in other cases + break only in -2 (97.6, hop moves to case 0 chain), goto label instead of continue (same), if-chain, if/else order, local decl order */
#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002fe0d0();
extern void FUN_002fdff0();
extern void FUN_002ff230(void);
extern void FUN_002ff250(void);
extern char FUN_002ff640[];
extern unsigned char g_1cb0c20;

/* FUN_002ff470 0x2FF470, 464 bytes */
void FUN_002ff470(void)
{
    int c, b, a;
    int i = 0;

    for (;;) {
        FUN_0011ee38(0, 0, &c, 0, &b);
        FUN_0011ed18(0, 0, &a);
        if (c != 2) {
            FUN_002fe0d0(16, FUN_002ff230);
            return;
        }
        switch (a) {
        case -1:
            FUN_002fe270(35, FUN_002ff250, 0);
            break;
        case 0:
            if (b == 0) {
                if (++i >= 5) {
                    FUN_002fe0d0(15, FUN_002ff230);
                    break;
                }
                continue;
            }
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &a);
            if (a < -10) {
                FUN_002fe0d0(17, FUN_002ff230);
            } else if (a <= 0) {
                FUN_002fe0d0(15, FUN_002ff230);
            } else {
                FUN_002fdff0(13, FUN_002ff640);
            }
            break;
        case -2:
            if (g_1cb0c20 != 0) {
                FUN_002fe270(35, FUN_002ff250, 0);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            break;
        default:
            FUN_002fe0d0(16, FUN_002ff230);
            break;
        }
        return;
    }
}
