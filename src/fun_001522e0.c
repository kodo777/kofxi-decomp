#include "symbols.h"

/* fun_001522e0 0x1522E0, 112 bytes */
void FUN_001522e0(void)
{
    unsigned int i = 0;
    int *p;

    if (g_92f0f8 != 0) {
        p = g_92eff0;
        do {
            FUN_00152350(*p);
            i++;
            p++;
        } while (i < g_92f0f8);
    }
    g_92f0f0 = g_92f0f8;
    g_92f0f8 = 0;
}
