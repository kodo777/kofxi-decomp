#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002fdff0(int a, void (*cb)(void));
extern void FUN_002fda10(void);
extern void FUN_002ff640(void);
extern void FUN_00300270(void);
extern void FUN_00300450(void);
extern void FUN_003005f0(void);

void FUN_003005f0(void)
{
    int c, b, a;
    FUN_0011ee38(0, 0, &a, &b, 0);
    FUN_0011ed18(0, 0, &c);
    if (a != 2) {
        FUN_002fe270(0, 0, (void (*)(void))(int)FUN_003005f0);
        return;
    }
    switch (c) {
    case -1:
        FUN_002fe1b0(35, FUN_00300270, 0);
        return;
    case 0:
        if (a != 2) {
            FUN_002fe1b0(0, 0, (void (*)(void))(int)FUN_00300450);
            return;
        }
        break;
    case -2:
        FUN_002fe1b0(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    default:
        FUN_002fe1b0(0, 0, (void (*)(void))(int)FUN_00300450);
        return;
    }
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &c);
    if (c > 0) {
        FUN_002fdff0(13, FUN_002ff640);
    } else if (b < 225) {
        FUN_002fe270(26, 0, (void (*)(void))(int)FUN_00300450);
    } else {
        FUN_002099d0(FUN_002fda10);
    }
}
