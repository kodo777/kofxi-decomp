#include "symbols.h"

/* versus_clampedDiff 0x342EE0, 144 bytes */
int versus_clampedDiff(int a)
{
    int v;
    if (g_1dedd90 != 4) {
        return 0;
    }
    v = (g_9e94f8 - g_9e9500) / 5;
    if (v > 9) {
        v = 9;
    } else if (v < -9) {
        v = -9;
    }
    return (a == g_9e9490) ? v : -v;
}
