#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int *d, int *e);
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002fdff0(int a, void (*cb)(void));
extern void FUN_002fec50(void);
extern void FUN_002fec70(void);
extern void FUN_002fee10(void);
extern void FUN_002ff1b0(void);
extern int FUN_002fea80(void);

/* FUN_002ff050 0x2FF050, 352 bytes */
void FUN_002ff050(void)
{
    int c, e, b, d;

    FUN_0011ee38(0, 0, &c, &d, &e);
    FUN_0011ed18(0, 0, &b);
    if (c != 2) {
        FUN_002fe0d0(9, FUN_002fec50);
    } else if ((unsigned)(b + 2) < 2) {
        FUN_002fe270(32, FUN_002fec70, 0);
    } else if (e == 0) {
        FUN_002fe270(2, FUN_002fee10, 0);
    } else {
        int r;
        if (d < 225) {
            FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
            FUN_0011ed18(0, 0, &b);
            if (b <= 0) {
                FUN_002fe0d0(10, FUN_002fec50);
                return;
            }
            r = FUN_002fea80();
            if (r >= 0 && r + d < 225) {
                FUN_002fe0d0(10, FUN_002fec50);
                return;
            }
        }
        FUN_002fdff0(7, FUN_002ff1b0);
    }
}
