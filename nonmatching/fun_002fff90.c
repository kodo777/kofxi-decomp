/* NON-MATCHING best attempt: best 66.8%: nested if(c!=2) fe270 else switch(b){-2;-1,0;default} gives beql at top right, but target tests -1 then 0 separately (beqz) and reuses a0=2 for the -2 c==2 check, default shares tail with lui a2 in delay slot; a1/a2 order in fe270 call differs; if-chain 66.2%, c==2-first 60.9% */
#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fda10(void);
extern void FUN_003000f0(void);
extern char g_1cb0c20;
/* FUN_002fff90 0x2FFF90, 352 bytes */
void FUN_002fff90(void)
{
    int c, d, b;
    int n = 0;

    while (1) {
        FUN_0011ee38(0, 0, &c, 0, &d);
        FUN_0011ed18(0, 0, &b);
        if (c != 0) {
            g_1cb0c20 = 1;
        }
        if (c != 2) {
            FUN_002fe270(0, 0, FUN_002fff90);
        } else {
            switch (b) {
            case -2:
                if (c == 2) {
                    FUN_002099d0(FUN_002fda10);
                } else {
                    FUN_002fe270(0, 0, FUN_002fff90);
                }
                break;
            case -1:
            case 0:
                if (c == 2) {
                    if (d == 0) {
                        n++;
                        if (n < 5) {
                            continue;
                        }
                        FUN_002099d0(FUN_002fda10);
                    } else {
                        FUN_002099d0(FUN_003000f0);
                    }
                } else {
                    FUN_002fe270(0, 0, FUN_002fff90);
                }
                break;
            default:
                FUN_002fe270(0, 0, FUN_002fff90);
                break;
            }
        }
        break;
    }
}
