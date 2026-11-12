/* NON-MATCHING best attempt: best 99.9%: only slti at vs v0 in the second range test (g_1dde818 <3 / >=5 condition shape) differs; tried <3||>=5, !(>=3&&<5), <3||>4, !(>2&&<5) */
#include "symbols.h"

extern void FUN_00302f50(int, int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00352f40 0x352F40, 432 bytes */
void FUN_00352f40(void)
{
    float t;
    int w, h, y, y2, x;

    if (!(g_1dde818 > 2 && g_1dde818 < 5)) {
        FUN_00155ca0();
        return;
    }
    if (g_1dfbf28 >= 0.05f) {
        g_1dfbf28 = g_1dfbf28 - 0.05f;
    } else {
        g_1dde810 = 2;
        g_1dfbf28 = 0.0f;
    }
    t = 1.0f - g_1dfbf28;
    h = 192.0f * t;
    w = 512.0f * t;
    y = 240 - w / 2;
    y2 = y - 16;
    x = 320 - h / 2;
    FUN_00302f50(x, y2, -22477, h, w, 32, 0, 192, 512, 208, 0, 2, 90);
    FUN_00302f50(x, y2, -22477, h, w, 32, 0, 192, 512, 255, 0, 3, 90);
}
