#include "symbols.h"

extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002fdff0(int a, void (*cb)(void));
extern void FUN_002fe060(int a, int b);
extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);
extern int FUN_002fea80(void);
extern int FUN_002fe460(void);
extern char s_4030e0[];
extern void FUN_002ffed0(void);
extern void FUN_002ffd70(void);
extern void FUN_002ff960(void);

/* FUN_002ffd60 0x2FFD60, 368 bytes */
void FUN_002ffd60(void)
{
    FUN_002fdff0(7, FUN_002ffd70);
}

void FUN_002ffd70(void)
{
    int a;
    int c;
    int d;
    int b;
    char buf[112];

    FUN_0011ee38(0, 0, &a, &b, &c);
    FUN_0011ed18(0, 0, &d);
    if (a != 2) {
        FUN_002fe0d0(9, FUN_002ffed0);
    } else if (c == 0) {
        FUN_002fe270(2, (void (*)(void))(int)FUN_002ff960, (void (*)(void))(int)FUN_002ffed0);
    } else {
        if (b < 225) {
            FUN_0011f028(0, 0, s_4030e0, 0, 1, buf);
            FUN_0011ed18(0, 0, &d);
            if (d <= 0) {
                FUN_002fe0d0(10, FUN_002ffed0);
                return;
            }
            {
                int r = FUN_002fea80();
                if (r >= 0 && r + b < 225) {
                    FUN_002fe0d0(10, FUN_002ffed0);
                    return;
                }
            }
        }
        if (FUN_002fe460()) {
            FUN_002fe060(8, 0);
        } else {
            FUN_002fe0d0(11, FUN_002ffed0);
        }
    }
}
