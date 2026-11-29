/* NON-MATCHING best attempt: best 97.7%: unchanged. Tried this round: optsweep hint #pragma opt_repositioncode on (blocks reordered, much worse), -2 as if(g){call;break;} g=1;continue; (same 97.7), switch followed by break out of for(;;) instead of return (same), do/while(retry) flag loop (worse, extra s-reg), static inline int tryOnce() for -2 (93.7, return value not folded), static inline void wrapper around the -2 call (same 97.7), default placed before case -2 in source (89.9). Remaining: target keeps unthreaded 'b 0x610' from -2 then-branch to a 'b end; nop' block (plus stray nop at 0x60c after the continue's b), and case -1 sets a1 (lui/addiu) before li a0 */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_002fdff0 FUN_002fdff0_shared_h
#define FUN_002ff230 FUN_002ff230_shared_h
#define FUN_002ff250 FUN_002ff250_shared_h
#define FUN_002ff640 FUN_002ff640_shared_h
#include "symbols.h"
#undef FUN_002fdff0
#undef FUN_002ff230
#undef FUN_002ff250
#undef FUN_002ff640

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
