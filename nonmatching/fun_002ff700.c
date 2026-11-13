/* NON-MATCHING best attempt: best 96.8%: target omits arg5 (a4) setup for FUN_0011f028 call (6-arg proto, uninit local costs a saved reg/frame), switch const -1 in t0 vs v0, tail else-block order for case -2/default; tried FP casts, redundant a==2 in case -2, if/else order */
#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fd4a0(void);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002ffab0(void);
extern void FUN_002ff960(void);
extern unsigned char g_1cb0c20;
extern unsigned char g_1cb0c28;

#define FP(f) ((void (*)(void))(int)(f))

/* FUN_002ff700 0x2FF700, 576 bytes */
void FUN_002ff700(void)
{
    int a, b, c;
    int i = 0;

    FUN_002fd4a0();
    do {
        FUN_0011ee38(0, 0, &a, 0, &b);
        FUN_0011ed18(0, 0, &c);
        if (a != 2) {
            g_1cb0c20 = 1;
            FUN_002fe0d0(9, FP(FUN_002ffed0));
            return;
        }
        switch (c) {
        case -1:
            g_1cb0c28 = 1;
            if (g_1cb0c20 != 0) {
                FUN_002fe270(12, FP(FUN_002ffab0), FP(FUN_002ffed0));
                return;
            }
            FUN_0011f028(0, 0, s_4030e0, 0, 0, 0);
            FUN_0011ed18(0, 0, &c);
            if (c > 0) {
                FUN_002fe270(6, FP(FUN_002ffb30), FP(FUN_002ffed0));
                return;
            }
            g_1cb0c20 = 1;
        case 0:
            if (b == 0) {
                i++;
                if (i < 5)
                    continue;
                FUN_002fe270(2, FP(FUN_002ff960), FP(FUN_002ffed0));
                return;
            }
            if (g_1cb0c28 != 0)
                FUN_002099d0(FP(FUN_002ffab0));
            else
                FUN_002099d0(FP(FUN_002ffb30));
            return;
        case -2:
            if (a == 2) {
                if (g_1cb0c20 != 0) {
                    g_1cb0c28 = 1;
                    FUN_002fe270(12, FP(FUN_002ff700), FP(FUN_002ffed0));
                } else {
                    g_1cb0c20 = 1;
                    continue;
                }
            } else {
                FUN_002fe0d0(9, FP(FUN_002ffed0));
            }
            return;
        default:
            FUN_002fe0d0(9, FP(FUN_002ffed0));
            return;
        }
    } while (1);
}
