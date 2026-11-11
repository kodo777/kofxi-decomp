#include "symbols.h"

extern unsigned short g_1dfbe96;
extern void FUN_002099d0(SceneFn fn);
extern void FUN_00346c60(int);
extern void FUN_00347640(int);
extern void FUN_0034b090(int);
extern void FUN_0034f670(int);
extern void FUN_0034f340(int);

/* FUN_003470c0 0x3470C0, 416 bytes */
void FUN_003470c0(void)
{
    if (g_1ddeac0) {
        switch (g_1ddeac8) {
        case 3:
            if (g_1ddfe7b) {
                if (g_1ddfe72 == 0x4221) {
                    FUN_002099d0(FUN_00347640);
                    return;
                } else if (g_1ddfe72 == 0x3131) {
                    FUN_002099d0(FUN_0034b090);
                    return;
                } else if (g_1ddfe72 == 0x1121) {
                    if (g_1dedd90 && g_1dfbea9)
                        FUN_002099d0(FUN_0034f670);
                    else
                        FUN_002099d0(FUN_0034f340);
                    return;
                } else {
                    FUN_00346c60(15);
                    return;
                }
            } else {
                if (g_1ddfe72 == 0x1121)
                    g_9e9478 = 0x10000;
                FUN_002099d0(g_92f78c);
            }
            break;
        case -2:
            FUN_00346c60(13);
            break;
        case -1:
        case 5:
            FUN_00346c60(15);
            break;
        }
    }
    g_1dfbe96--;
    if (g_1dfbe96 == 0)
        FUN_00346c60(13);
}
