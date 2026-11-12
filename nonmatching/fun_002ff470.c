/* NON-MATCHING best attempt: best 88.9%: switch(a) cases ordered -1,0,-2 with breaks gives right dispatch; remaining: case -1 call has li a0 / addiu a1 order swapped, target 4 bytes longer (extra b+nop chain after -2 case). Tried if-chain, return vs break, if/else in -2, local decl order (c,b,a) */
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
            if (g_1cb0c20 == 0) {
                g_1cb0c20 = 1;
                continue;
            } else {
                FUN_002fe270(35, FUN_002ff250, 0);
            }
            break;
        default:
            FUN_002fe0d0(16, FUN_002ff230);
            break;
        }
        return;
    }
}
