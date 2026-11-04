#include "symbols.h"

/* FUN_0017bfa0 0x17BFA0, 160 bytes */
void FUN_0017bfa0(int p)
{
    int i;
    int cnt;
    int n;

    cnt = 0;
    i = 0;
    n = g_9bdaa0;

    if (n > 0) {
        do {
            if (g_9bda58[i & 0xff] & 3) {
                cnt = (cnt + 1) & 0xff;
            }
            i = (i + 1) & 0xff;
        } while (i < n);
    }
    if (cnt == 0) {
        FUN_001a0cf0();
        scene_change(FUN_0017c040, p);
    }
}
