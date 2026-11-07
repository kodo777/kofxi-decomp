#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int e);
extern void FUN_002fdff0(int a, void (*cb)(void));
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002fec50(void);
extern void FUN_002fec70(void);
extern void FUN_002feee0(void);

/* FUN_002fee10 0x2FEE10, 208 bytes */
void FUN_002fee10(void)
{
    int r;
    int s = 0;

    FUN_0011ee38(0, 0, &r, 0, 0);
    FUN_0011ed18(0, 0, &s);
    if (r != 2) {
        FUN_002fe0d0(33, FUN_002fec50);
    } else if (s == -1) {
        FUN_002fe270(32, FUN_002fec70, 0);
    } else if (s == -2) {
        FUN_002fe270(32, FUN_002fec70, 0);
    } else {
        FUN_002fdff0(3, FUN_002feee0);
    }
}
