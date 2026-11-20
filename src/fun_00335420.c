#include "symbols.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int  FUN_00336af0(int a, int b);
extern void FUN_00334f60();
extern void FUN_003356c0();

/* FUN_00335420 0x335420, 672 bytes */
void FUN_00335420(void)
{
    int st;

    st = g_1dde818;
    switch (st) {
    case 0:
        FUN_0032fcd0();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 12) {
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70(FUN_003356c0, 1, 0, -128, 48, 344);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5:
                FUN_0032ff70(FUN_003356c0, 0, g_1dde7c8, -288, (g_1dde7c8 - 1) * 64 + 80, 40);
                g_1dde7c8++;
                break;
            case 6: case 7: case 8: case 9: case 10:
                FUN_0032ff70(FUN_003356c0, 1, g_1dde7c8, 640, (g_1dde7c8 - 6) * 64 + 80, 320);
                g_1dde7c8++;
                break;
            case 11:
                FUN_00330010(FUN_003356c0, 1, 11, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
        }
        g_1dde7d0++;
        break;
    case 2:
        if (FUN_00336af0(0x2000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        } else if (FUN_00336af0(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00334f60);
            g_1dde820 = 7;
            g_1dde800 = g_1dde808;
            g_1dde818 = 0;
        }
        break;
    }
}
