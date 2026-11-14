/* NON-MATCHING best attempt: best 94.0%: 302ea0 call: target passes 7 reg args then 32,112,0,0 on stack with a7 unset (ours puts 32 in a7); switch case order (13..2 descending, g_1dde820 loaded into a1 early) and first-chain register differ; tried int/long long/variadic prototypes */
#include "symbols.h"

extern unsigned char g_1dfbf18;
extern void FUN_00302ea0(int, int, int, int, int, int, int, long long, long long, long long, long long);
extern void FUN_00302d10(int);
extern void FUN_00302bf0(void *, int, int, int, int);
extern char s_3d1890[];

/* FUN_00331180 0x331180, 736 bytes */
void FUN_00331180(int *arg0)
{
    int *p = (int *)arg0[4];
    int v;

    if (g_1dde820 == 0) {
        if (g_1dde818 == 10) {
            FUN_00155ca0();
            return;
        }
    }
    if (g_1dde820 == 19) {
        if (g_1dde818 == 10) {
            FUN_00155ca0();
            return;
        }
    }
    if (g_1dde820 == 18) {
        FUN_00155ca0();
        return;
    }
    FUN_0030d4f0();
    switch (g_1dde820) {
    case 13: case 12: case 11: case 10: case 9: case 8:
    case 5: case 4: case 3: case 2:
        FUN_00302ea0(0, 0, -22497, 640, 448, 0, 0, 32, 112, 0, 0);
        break;
    case 19:
        if (g_1dfbf18 == 0)
            FUN_00302ea0(0, 0, -22497, 640, 448, 0, 0, 32, 112, 0, 0);
        break;
    }
    if (g_1dde820 != 19)
        FUN_00302d10(19);
    else if (g_1dfbf18 == 0)
        FUN_00302d10(19);
    if (g_1dde820 == 0 || g_1dde820 == 1 || g_1dde820 == 14) {
        if (p[2] != g_1dde808) {
            p[5] = 5;
            p[2] = g_1dde808;
        }
        if (p[5] >= 0) {
            if (p[4] >= 166)
                p[3] = -p[3];
            if (p[4] < 16)
                p[3] = 1;
            p[4] = p[4] + p[3];
            p[5] = p[5] - 1;
        }
        v = p[4];
        FUN_00302bf0(s_3d1890, 432, 16, -22457, v < 90 ? v + 270 : v - 90);
    }
}
