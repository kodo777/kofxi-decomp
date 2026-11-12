/* NON-MATCHING best attempt: best 93.4%: FUN_002fec50 thunk matches 100%; FUN_002fec70 same size class but a0/a1 arg-setup order in jal delay slots (li a0 hoisted before lui a1) and -2 case join block (li a0,1 should fill delay slot of b to shared sb) differ. Shape found: if(a!=2){else} else switch with case order -1,(nested case 0 in else of g!=0),-2; tried if/else swaps */
#include "symbols.h"

extern void FUN_002fd4a0(void);
extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fee10(void);
extern void FUN_002fef50(void);
extern void FUN_002fec70(void);
extern unsigned char g_1cb0c20;

/* FUN_002fec50 0x2FEC50, 448 bytes */
void FUN_002fec50(void)
{
    FUN_002fe270(20, FUN_002fec70, 0);
}

void FUN_002fec70(void)
{
    int a;
    int b;
    int c;
    int i = 0;

    FUN_002fd4a0();
    while (1) {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(9, FUN_002fec50);
            return;
        } else {
            switch (c) {
            case -1:
                if (g_1cb0c20 != 0) {
                    FUN_002fe270(32, FUN_002fec70, 0);
                    return;
                } else {
                    g_1cb0c20 = 1;
            case 0:
                    if (b == 0) {
                        i++;
                        if (i >= 5) {
                            FUN_002fe270(2, FUN_002fee10, FUN_002fec50);
                            return;
                        }
                        continue;
                    }
                    FUN_002099d0(FUN_002fef50);
                    return;
                }
            case -2:
                if (a == 2) {
                    if (g_1cb0c20 != 0) {
                        FUN_002fe270(32, FUN_002fec70, 0);
                    } else {
                        g_1cb0c20 = 1;
                        continue;
                    }
                    g_1cb0c20 = 1;
                } else {
                    FUN_002fe0d0(9, FUN_002fec50);
                    g_1cb0c20 = 1;
                }
                return;
            default:
                FUN_002fe0d0(9, FUN_002fec50);
                return;
            }
        }
    }
}
