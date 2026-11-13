/* NON-MATCHING best attempt: best 97.3%: switch var lives in a2 instead of a3 and lui a0 (fn ptr) scheduled earlier in cases 1-5/6-10; tried local n, y temp, signed char param, shift form */
#include "symbols.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(int a, int b, signed char c, int d, int e, int f);
extern void FUN_00330010(int a, int b, int c, int d, int e, int f);
extern int  FUN_00336af0(int a, int b);
extern void FUN_00334f60();
extern void FUN_003356c0();

/* FUN_00335420 0x335420, 672 bytes */
void FUN_00335420(void)
{
    int y;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde818 = g_1dde818 + 1;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 12) {
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70((int)FUN_003356c0, 1, 0, -128, 48, 344);
                g_1dde7c8 = g_1dde7c8 + 1;
                break;
            case 1: case 2: case 3: case 4: case 5:
                y = (g_1dde7c8 - 1) * 64 + 80;
                FUN_0032ff70((int)FUN_003356c0, 0, g_1dde7c8, -288, y, 40);
                g_1dde7c8 = g_1dde7c8 + 1;
                break;
            case 6: case 7: case 8: case 9: case 10:
                y = (g_1dde7c8 - 6) * 64 + 80;
                FUN_0032ff70((int)FUN_003356c0, 1, g_1dde7c8, 640, y, 320);
                g_1dde7c8 = g_1dde7c8 + 1;
                break;
            case 11:
                FUN_00330010((int)FUN_003356c0, 1, 11, 640, 400, 480);
                g_1dde7c8 = g_1dde7c8 + 1;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        g_1dde7d0 = g_1dde7d0 + 1;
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
