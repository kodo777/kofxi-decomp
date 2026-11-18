#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern int FUN_002fea80(void);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002ffd60(void);
extern void FUN_002ff960(void);
extern void FUN_002ffab0(void);
extern char g_1cb0c28;

/* FUN_002ffb30 0x2FFB30, 560 bytes */
void FUN_002ffb30(void)
{
    int i;
    int r, a, b, c;
    char buf[112];

    for (i = 0;;) {
        FUN_0011ee38(0, 0, &a, &b, &c);
        FUN_0011ed18(0, 0, &r);
        switch (r) {
        case -1:
        case -2:
            if (a != 2) {
                FUN_002fe0d0(9, FUN_002ffed0);
                return;
            }
            if (c == 0) {
                if (++i < 5) continue;
                FUN_002fe270(2, FUN_002ff960, FUN_002ffed0);
                return;
            }
            g_1cb0c28 = 1;
            FUN_002fe270(12, (void (*)(void))(int)FUN_002ffab0, (void (*)(void))(int)FUN_002ffed0);
            return;
        case 0:
            if (a != 2) {
                FUN_002fe0d0(9, FUN_002ffed0);
                return;
            }
            if (c == 0) {
                if (++i < 5) continue;
                FUN_002fe270(2, FUN_002ff960, FUN_002ffed0);
                return;
            }
            {
                if (b < 225) {
                    FUN_0011f028(0, 0, s_4030e0, 0, 1, buf);
                    FUN_0011ed18(0, 0, &r);
                    if (r > 0) {
                        int v = FUN_002fea80();
                        if (v >= 0 && v + b < 225) {
                            FUN_002fe0d0(10, FUN_002ffed0);
                            return;
                        }
                        FUN_002099d0(FUN_002ffd60);
                        return;
                    }
                    FUN_002fe0d0(10, FUN_002ffed0);
                    return;
                }
                FUN_002099d0(FUN_002ffd60);
                return;
            }
        default:
            FUN_002fe0d0(9, FUN_002ffed0);
            return;
        }
    }
    FUN_002fe270(2, FUN_002ff960, FUN_002ffed0);
}
