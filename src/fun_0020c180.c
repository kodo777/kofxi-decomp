#include "symbols.h"

extern void FUN_00101150(int, int);
extern void FUN_001017f0(void *, int);
extern void FUN_0020bbd0(int, int, int);
extern void FUN_0020c040(void);
extern void FUN_0020c0f0(void);
extern void FUN_0020c110(void);

/* FUN_0020c180 0x20C180, 352 bytes */
void FUN_0020c180(int arg)
{
    char buf[96];
    int p;
    int i, j;
    int a, b;

    g_1c0a498 = 0;
    FUN_0020c110();
    p = arg + 0x400;
    FUN_0020c0f0();
    for (i = 0, a = 0; i < 20; i++, a += 32) {
        for (j = 0, b = 0; j < 15; j++, b += 32) {
            FUN_00101150(0, 0);
            FUN_001014c8(buf, g_1c0a498 * 8 + 0x3480, 4, 0x13, 0, 0, 32, 32);
            FUN_0010cee0(0);
            FUN_001017f0(buf, p);
            p += 0x400;
            FUN_00101150(0, 0);
            FUN_0020bbd0(a, b, g_1c0a498);
            g_1c0a498 = g_1c0a498 + 1;
            if (g_1c0a498 == 32) {
                FUN_0020c040();
                g_1c0a498 = 0;
            }
        }
    }
    if (g_1c0a498 != 0) {
        FUN_0020c040();
        g_1c0a498 = 0;
    }
}
