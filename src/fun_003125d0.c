#include "symbols.h"

extern void FUN_0020eb80(int a);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00312630(void);

/* FUN_003125d0 0x3125D0, 96 bytes */
void FUN_003125d0(int a, int b)
{
    if (a == 10) {
        FUN_0020eb80(b);
        g_1dfbe90 = -b;
    } else {
        g_1dfbe90 = 0;
    }
    FUN_002099d0(FUN_00312630);
}
