/* NON-MATCHING best attempt: best 99.8%: only last switch compare uses v1 (ours) vs a3 (target, li a3,1 hoisted); tried cast call, K&R proto, case order, local one, if-chain (worse) */
#include "symbols.h"

extern int FUN_00171ab0(int a);
extern void FUN_0016a220();
extern unsigned char s_3dc770[];

/* FUN_0013ce20 0x13CE20, 192 bytes */
void FUN_0013ce20(int *a, unsigned char *b)
{
    int r;
    a[143] |= 0x80;
    r = FUN_00171ab0(a[55]);
    switch (s_3dc770[b[516]]) {
    case 1:
    case 2:
    case 3:
        FUN_0016a220(r, 8, 0, 1);
        break;
    case 4:
        FUN_0016a220(r, 7, 0, 1);
        break;
    default:
        FUN_0016a220(r, 8, 0);
        break;
    }
}
