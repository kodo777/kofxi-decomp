#include "symbols.h"

extern int FUN_003430a0(void);

/* FUN_00343100 0x343100, 128 bytes */
int FUN_00343100(void)
{
    int a, b;
    a = g_1ddfe48 + 1;
    g_1ddfe48 = a;
    if (a > 180) {
        if (FUN_003430a0() == 0) {
            b = g_1ddfe40 + 1;
            g_1ddfe40 = b;
            if (b > 3) {
                return -1;
            }
        } else {
            g_1ddfe40 = 0;
        }
        g_1ddfe48 = 0;
    }
    return 0;
}
