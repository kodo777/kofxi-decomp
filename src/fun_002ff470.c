/* NON-MATCHING best attempt: best 99.8%: was 97.7. Fix: cases -1/0/-2 end in return (each branch of case 0's a<-10/a<=0/else chain its own return), default: break; then break out of for(;;) and call menu_showMessageConfirm(16,...) after the loop (gives the unthreaded b 0x610 and the lui in the default's delay slot). Only remaining diff: case -1 call schedules lui a1; addiu a1; li a0 (target) vs lui a1; li a0; addiu a1 (ours; -2's identical call matches). Tried for -1: local fn pointer var (same), cast of FUN_002ff250 (same), case -1 moved after -2 in source (worse: layout follows source). Next: permuter on scheduling, or a different arg shape for the -1 call */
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
            { int p = (int)FUN_002ff250; menu_showChoiceDefaultSecond(35, (void *)p, 0); }
            return;
        case 0:
            if (b == 0) {
                if (++i >= 5) {
                    menu_showMessageConfirm(15, save_readAskStart);
                    return;
                }
                continue;
            }
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &a);
            if (a < -10) {
                menu_showMessageConfirm(17, save_readAskStart);
                return;
            }
            if (a <= 0) {
                menu_showMessageConfirm(15, save_readAskStart);
                return;
            }
            menu_showMessageBrief(13, save_readFiles);
            return;
        case -2:
            if (g_1cb0c20 != 0) {
                { int p = (int)FUN_002ff250; menu_showChoiceDefaultSecond(35, (void *)p, 0); }
            } else {
                g_1cb0c20 = 1;
                continue;
            }
            return;
        default:
            break;
        }
        break;
    }
    menu_showMessageConfirm(16, save_readAskStart);
}
