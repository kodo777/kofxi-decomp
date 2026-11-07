#include "symbols.h"

void FUN_0031eeb0(void)
{
    short *p;
    if (g_1da2a10 != 0) {
        FUN_0031ea70();
        p = g_1da42c0;
        if (g_1da2a10 != 0) {
            do {
                FUN_0031eb30(p);
                p += 3;
                if (g_1da2a90 >= 32) {
                    FUN_0031ea90();
                    FUN_0031ea70();
                }
            } while (--g_1da2a10 != 0);
        }
        if (g_1da2a90 != 0) {
            FUN_0031ea90();
        }
    }
}
