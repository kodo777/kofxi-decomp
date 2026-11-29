/* NON-MATCHING best attempt: best 97.7%: unchanged. Tried this round: optsweep hint #pragma opt_repositioncode on (blocks reordered, much worse), -2 as if(g){call;break;} g=1;continue; (same 97.7), switch followed by break out of for(;;) instead of return (same), do/while(retry) flag loop (worse, extra s-reg), static inline int tryOnce() for -2 (93.7, return value not folded), static inline void wrapper around the -2 call (same 97.7), default placed before case -2 in source (89.9). Remaining: target keeps unthreaded 'b 0x610' from -2 then-branch to a 'b end; nop' block (plus stray nop at 0x60c after the continue's b), and case -1 sets a1 (lui/addiu) before li a0 */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define menu_showMessageBrief FUN_002fdff0_shared_h
#define save_readAskStart FUN_002ff230_shared_h
#define FUN_002ff250 FUN_002ff250_shared_h
#define save_readFiles FUN_002ff640_shared_h
#include "symbols.h"
#undef menu_showMessageBrief
#undef save_readAskStart
#undef FUN_002ff250
#undef save_readFiles

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void menu_showMessageConfirm();
extern void menu_showMessageBrief();
extern void save_readAskStart(void);
extern void FUN_002ff250(void);
extern char save_readFiles[];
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
            menu_showMessageConfirm(16, save_readAskStart);
            return;
        }
        switch (a) {
        case -1:
            menu_showChoiceDefaultSecond(35, FUN_002ff250, 0);
            break;
        case 0:
            if (b == 0) {
                if (++i >= 5) {
                    menu_showMessageConfirm(15, save_readAskStart);
                    break;
                }
                continue;
            }
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &a);
            if (a < -10) {
                menu_showMessageConfirm(17, save_readAskStart);
            } else if (a <= 0) {
                menu_showMessageConfirm(15, save_readAskStart);
            } else {
                menu_showMessageBrief(13, save_readFiles);
            }
            break;
        case -2:
            if (g_1cb0c20 != 0) {
                menu_showChoiceDefaultSecond(35, FUN_002ff250, 0);
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            break;
        default:
            menu_showMessageConfirm(16, save_readAskStart);
            break;
        }
        return;
    }
}
