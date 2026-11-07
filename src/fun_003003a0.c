#include "symbols.h"

int FUN_002fe770(void);
void FUN_002fe060(int a, int b);
void FUN_002fe0d0(int a, void (*b)(void));

void FUN_003003a0(void) {
    int v;
    v = FUN_002fe770();
    if (v > 0) {
        FUN_002fe060(14, 0);
        return;
    }
    FUN_0011f028(0, 0, s_4030e0, 0, -1, 0);
    FUN_0011ed18(0, 0, &v);
    if (v >= -10 && v <= 0) {
        FUN_002fe0d0(15, FUN_002fff90);
        return;
    }
    FUN_002fe0d0(17, FUN_002fff90);
}
