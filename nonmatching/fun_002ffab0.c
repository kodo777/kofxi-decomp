/* NON-MATCHING best attempt: best 98.7%: li a0,6 emitted first, target puts it in jal delay slot after the lui/addiu of a1/a2 (a4/a5 vs t0/t1 are only names); tried if/else, early return, short/uchar param, temp fn-ptr locals */
#include "symbols.h"

/* FUN_002ffab0 0x2FFAB0, 128 bytes */
void FUN_002ffab0(void)
{
    int n;
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &n);
    if (n > 0) {
        void (*f)(void) = FUN_002ffb30;
        void (*g)(void) = FUN_002ffed0;
        FUN_002fe270(6, f, g);
    } else {
        FUN_002fdfa0(FUN_002ffb30);
    }
}
