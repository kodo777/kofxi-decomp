#include "symbols.h"

int FUN_00342d30(void) {
    int target;
    int t;

    if (g_1de4360 < 31) {
        target = g_1de4360 * 6 + 270;
    } else {
        target = 450 - (g_1de4360 - 30) * 6;
    }
    if (g_1de4350 != g_1de4378) {
        if (target < g_1de4358 + 6 && g_1de4358 - 6 < target) {
            t = (g_1de4360 == 59) ? 0 : g_1de4360 + 1;
            g_1de4360 = t;
            if (t < 31) {
                target = t * 6 + 270;
            } else {
                target = 450 - (t - 30) * 6;
            }
        }
        g_1de4350 = g_1de4378;
    }
    if (g_1de4358 < target) {
        g_1de4358 = g_1de4358 + 1;
    } else if (target < g_1de4358) {
        g_1de4358 = g_1de4358 - 1;
    }
    return g_1de4358;
}
