#include "symbols.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void FUN_00330010(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int FUN_00336520(signed char a, int b);
extern int FUN_003367c0(signed char a, int b);
extern int FUN_001a3420(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void task_create(void (*fn)(), char *name, int a, int b, int c);
extern void gameOpts_reset(void);
extern void FUN_003321e0();
extern void FUN_00332800();
extern void FUN_00331760();
extern char s_404648[];
#define GO(m) (*(signed char *)&g_gameOpts.m)

/* FUN_00331ca0 0x331CA0, 1344 bytes */
void FUN_00331ca0(void)
{
    short s;
    int a, n;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 1) && g_1dde7c8 < 11) {
            switch (g_1dde7c8) {
            case 0:
                FUN_0032ff70(FUN_003321e0, 1, 0, 640, 48, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5: case 6:
                FUN_0032ff70(FUN_003321e0, 0, g_1dde7c8, -512, (g_1dde7c8 - 1) * 32 + 80, 352);
                g_1dde7c8++;
                break;
            case 7:
                FUN_0032ff70(FUN_003321e0, 0, g_1dde7c8, -512, 288, 352);
                g_1dde7c8++;
                break;
            case 8:
                FUN_0032ff70(FUN_003321e0, 0, g_1dde7c8, -512, 336, 352);
                g_1dde7c8++;
                break;
            case 9:
                FUN_00330010(FUN_003321e0, 0, g_1dde7c8, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 10:
                FUN_0032ff70(FUN_003321e0, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            task_create(FUN_00332800, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s = FUN_001a3420(2, 0, 0);
        g_1dde808 = (signed char)FUN_00336520(g_1dde808, 12);
        switch (g_1dde808) {
        case 0: GO(o0) = FUN_003367c0(GO(o0), 2); break;
        case 1: GO(o1) = FUN_003367c0(GO(o1), 8); break;
        case 2: GO(o2) = FUN_003367c0(GO(o2), 6); break;
        case 3: GO(o4) = FUN_003367c0(GO(o4), 3); break;
        case 4: GO(o3) = FUN_003367c0(GO(o3), 2); break;
        case 5: GO(o5) = FUN_003367c0(GO(o5), 8); break;
        case 6: GO(o6) = FUN_003367c0(GO(o6), 8); break;
        case 7: GO(o7) = FUN_003367c0(GO(o7), 2); break;
        case 8: GO(o8) = FUN_003367c0(GO(o8), 2); break;
        case 9: GO(o9) = FUN_003367c0(GO(o9), 2); break;
        case 10: GO(oA) = FUN_003367c0(GO(oA), 2); break;
        }
        if (s & 1) {
            gameOpts_reset();
            g_1dde7f8 = 0;
            FUN_0014e3f0(294, 0);
        } else if (((s & 0x2000) && g_1dde808 == 11) || (s & 0x4000)) {
            if (s & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818 = g_1dde818 + 1;
        }
        break;
    case 4:
        FUN_00156380((int)FUN_00331760);
        g_1dde820 = 1;
        g_1dde818 = 0;
        g_1dde800 = 0;
        g_1dde7f8 = 0;
        break;
    }
}
