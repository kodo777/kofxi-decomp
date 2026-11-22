/* NON-MATCHING best attempt: best 84.8%: FUN_003411b0 takes only 3 args (src/fun_00341190.c), so a3 is just a dead/leftover origin temp. Retry 3 attempts all 72.6%: natural order ox(aa8),oy(aac) as int locals then x=ox+(g98+(float)(a0*d)); explicit (float)ox; static inline origin() helper - CW always folds the int trunc of ox/oy straight into x/y (no mtc1/cvt.s.w reconversion), target keeps trunc+reconvert. Untried: ox/oy via non-inline-able path, unsigned/short locals, x via separate float temp. Code below is the earlier 84.8% attempt (4-arg prototype passes a3). */
#include "symbols.h"

void FUN_003411b0(int a, int b, int c, int d);

/* FUN_003414a0 0x3414A0, 416 bytes */
void FUN_003414a0(unsigned int a0, unsigned int a1)
{
    int a2 = (int)(128.0f * g_1ddea94);
    int a3, t0, x, y;
    a3 = (int)(2048.0f - (float)(g_1ddeaac >> 1) * g_1ddea94);
    t0 = (int)(2048.0f - (float)(g_1ddeaa8 >> 1) * g_1ddea94);
    x = (int)((float)t0 + (g_1ddea98 + (float)(a0 * a2)));
    y = (int)((float)a3 + (g_1ddea9c + (float)(a1 * a2)));
    if (x + a2 < 1024) {
        a2 = 0;
    }
    FUN_003411b0(x, y, a2, a3);
}
