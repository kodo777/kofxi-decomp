#include "symbols.h"

extern char s_404f08[];
extern int g_1ddea6c;
extern unsigned char g_3d3f08[];
extern void task_create(void (*fn)(void), char *name, int a, int b, int c);
extern void FUN_0032fcd0(void);
extern void FUN_0030d680(void);
extern void FUN_00341080(void);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032ff70(void (*fn)(void), int b, signed char c, int d, int e, int f);
extern void FUN_0033e330(void (*fn)(void), int a1, signed char a2, int a3, int t0,
                         int t1, int t2, int t3, int s0, int s8);
extern void FUN_0033f940(void);
extern void FUN_00340870(void);
extern void FUN_00340e10(void);
extern void FUN_0033e400(void);

void FUN_0033ea40(void)
{
    int s0;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        g_1dde818 += 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3)) {
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70(FUN_0033f940, 1, g_1dde7c8, 640, 80, 320);
                g_1dde7c8 += 1;
                break;
            case 1:
            case 2:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 128, 0, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 128, 320, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 3:
            case 4:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 216, 24, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 216, 344, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 5:
            case 6:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 304, 0, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 304, 320, s0 + 3, s0 + 4, s0 + 5, 1);
                g_1dde7c8 += 2;
                break;
            case 7:
                FUN_0032ff70(FUN_0033f940, 0, 7, -288, 400, 64);
                g_1dde7c8 += 1;
                break;
            case 8:
                FUN_0032ff70(FUN_0033f940, 1, 8, 640, 400, 480);
                g_1dde7c8 += 1;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && g_1dde7c8 >= 9) {
            task_create(FUN_00340870, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 += 1;
        }
        g_1dde7d0 += 1;
        break;
    case 2:
        if (g_1dde7d0 < 85) {
            if (++g_1dde7d0 == 85)
                FUN_0030d680();
        }
        break;
    case 3:
        if (g_1dde810 & 2) {
            g_1ddea64 += g_1ddea6c;
            if (g_1ddea64 < 0)
                g_1ddea64 = g_3d3f08[g_1ddea78] - 1;
            else if (g_1ddea64 >= g_3d3f08[g_1ddea78])
                g_1ddea64 = 0;
            g_1ddea68 = 0;
            g_1dde810 = 0;
            g_1dde7d0 = 0;
            g_1dde7c8 = 0;
            g_1dde818 = 4;
        }
        break;
    case 4:
        if (!(g_1dde7d0++ & 3)) {
            switch (g_1dde7c8) {
            case 1:
            case 2:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 128, 0, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 128, 320, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 3:
            case 4:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 216, 24, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 216, 344, s0 + 3, s0 + 4, s0 + 5, 0);
                g_1dde7c8 += 2;
                break;
            case 5:
            case 6:
                s0 = (g_1dde7c8 - 1) * 3;
                FUN_0033e330(FUN_0033f940, 0, g_1dde7c8, -288, 304, 0, s0, s0 + 1, s0 + 2, 0);
                FUN_0033e330(FUN_0033f940, 1, g_1dde7c8 + 1, 608, 304, 320, s0 + 3, s0 + 4, s0 + 5, 1);
                g_1dde7c8 += 2;
                break;
            case 0:
            case 7:
            case 8:
                g_1dde7c8 += 1;
                break;
            }
        }
        if (g_1dde810 & 2) {
            task_create(FUN_00340870, s_404f08, 0, 0, 0);
            g_1dde810 = 0;
            g_1dde818 = 2;
        }
        break;
    case 9:
        if ((g_1dde810 & 1) && (g_1dde810 & 2) && (g_1dde810 & 4)) {
            g_1ddea60 = 2;
            FUN_00156380((int)FUN_00340e10);
            g_1dde818 = 0;
            FUN_00302ea0(0, -16, -1, 640, 480, 0, 0, 16, 16, *(unsigned char *)&g_1dde7e8, 0, 0);
            g_1dde820 = 18;
        }
        break;
    case 10:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_0033e400);
            g_1dde820 = 14;
            g_1dde818 = 0;
            g_1dde800 = 1;
            if (!g_1ddea78)
                g_1dde800 = 0;
            FUN_00341080();
        }
        break;
    }
}
