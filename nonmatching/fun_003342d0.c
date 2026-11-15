/* NON-MATCHING best attempt: best 98.5%: only lui/addiu a0 (FUN_003347c0) vs addiu t0 (n-2)*32+160 scheduling in case 2..8 differs; tried local n, temp for y, <<5 form, stmt order (fixed), callee prototypes (int,char,char,short,short,int) = 98.4% (lui a0 placed right but extra short sext on a4), (int,int,char,int,int,int) and (int,char,char,short,int,int) = 98.5% unchanged */
#include "symbols.h"
#include "menuctx.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(int, char, char, short, int, int);
extern void FUN_00330010(int, int, int, int, int, int);
extern void FUN_003347c0();
extern void FUN_00334e00();
extern int FUN_00336520(int, int);
extern int FUN_003367c0(int, int);
extern int FUN_00336920(int, int);
extern void FUN_00336ca0(void);
extern void FUN_0014e3f0(int, int);
extern int FUN_001a3420(int, int, int);
extern void FUN_001a4610(int);
extern void FUN_001a4950(void);
extern int FUN_00128ef8(void);
extern void FUN_002041a0(void);
extern void FUN_00203ea0(int);
extern void FUN_00205410(void);
extern int task_create(void *, char *, int, int, int);
extern char s_404648[];
extern void FUN_00331760();
#define S8(x) (*(signed char *)&(x))

/* FUN_003342d0 0x3342D0, 1264 bytes */
void FUN_003342d0(void)
{
    short s0;
    int t;
    int n;

    switch (g_1dde818) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = 0;
        g_1dde818++;
        FUN_001a4610(1);
        FUN_001a4950();
        g_menuCtx->f0 = FUN_00128ef8() % 32;
        g_menuCtx->f64 = 0;
        FUN_002041a0();
        FUN_00203ea0(g_menuCtx->f0);
        FUN_00205410();
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && (n = g_1dde7c8) < 11) {
            switch (n) {
            case 0:
                FUN_0032ff70((int)FUN_003347c0, 1, 0, 640, 48, 360);
                g_1dde7c8++;
                break;
            case 1:
                FUN_0032ff70((int)FUN_003347c0, 1, 1, 640, 96, 344);
                g_1dde7c8++;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                FUN_0032ff70((int)FUN_003347c0, 0, n, -352, ((n - 2) << 5) + 160, 200);
                g_1dde7c8++;
                break;
            case 9:
                FUN_00330010((int)FUN_003347c0, 0, 9, -352, 400, 200);
                g_1dde7c8++;
                break;
            case 10:
                FUN_0032ff70((int)FUN_003347c0, 1, 10, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(FUN_00334e00, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        s0 = FUN_001a3420(2, 0, 0);
        g_1dde808 = (signed char)FUN_00336520((signed char)g_1dde808, 8);
        switch (g_1dde808) {
        case 0:
            S8(g_9cb280) = FUN_003367c0(S8(g_9cb280), 2);
            break;
        case 1:
            g_1dde7f8 = g_9cb283 + 24;
            t = FUN_00336920(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb283 = t - 24;
            break;
        case 2:
            g_1dde7f8 = g_9cb284 + 24;
            t = FUN_00336920(g_1dde7f8, 48);
            g_1dde7f8 = t;
            g_9cb284 = t - 24;
            break;
        case 3:
            S8(g_9cb282) = FUN_003367c0(S8(g_9cb282), 2);
            break;
        case 4:
            S8(g_9cb281) = FUN_003367c0(S8(g_9cb281), 6);
            break;
        case 5:
            S8(g_9cb285) = FUN_003367c0(S8(g_9cb285), 2);
            break;
        case 6:
            S8(g_9cb286) = FUN_003367c0(S8(g_9cb286), 3);
            break;
        }
        if (s0 & 1) {
            FUN_00336ca0();
            FUN_0014e3f0(294, 0);
        }
        if (((s0 & 0x2000) && g_1dde808 == 7) || (s0 & 0x4000)) {
            if (s0 & 0x2000) {
                FUN_0014e3f0(294, 0);
            } else {
                FUN_0014e3f0(318, 0);
            }
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde800 = 3;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
