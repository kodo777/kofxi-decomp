#include "symbols.h"

extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002ff050(void);
extern void FUN_002fec50(void);
extern void FUN_0011ee38(int a, int b, int *c, int *d, int e);

/* FUN_002fef50 0x2FEF50, 256 bytes */
void FUN_002fef50(void)
{
    int c;
    int b;
    int a;

    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &b);
    if (b > 0) {
        FUN_002fe270(6, (void (*)(void))(int)FUN_002ff050, (void (*)(void))(int)FUN_002fec50);
    } else {
        FUN_0011ee38(0, 0, &c, &a, 0);
        FUN_0011ed18(0, 0, &b);
        if (b == -5 || b < -10) {
            FUN_002fe0d0(21, FUN_002fec50);
        } else if (a < 225) {
            FUN_002fe0d0(10, FUN_002fec50);
        } else {
            FUN_002ff050();
        }
    }
}
