/* NON-MATCHING best attempt: best 98.3%: only case 1-5 of the g_7c8 jump-table switch differs: target computes addiu t0,v0,0x90 (arg5) before move a1/li a3, ours places it after. Tried local y, local n, param types int. Found: outer switch cases in order 0..3, a1 arg=1 in cases 0/7 and 2 in 336 7c0 cases 0/1 (CSE'd consts), unprototyped FUN_003367c0, lb via signed char casts */
#include "symbols.h"

extern void FUN_0032fcd0(void);
extern void FUN_0032ff70(int, char, char, int, int, int);
extern void FUN_00330010(int, char, char, int, int, int);
extern int FUN_00336520(int, int);
extern int FUN_003367c0();
extern void FUN_00336880(void);
extern int FUN_003369a0(unsigned short, signed char);
extern void FUN_00336d00(void);
extern void FUN_00333d60();
extern void FUN_00334170();
extern void FUN_00331760();
extern void FUN_0014caf0(int);
extern void FUN_0014e3f0(int, int);
extern void task_create(void (*)(), char *, int, int, int);
extern short FUN_001a3420(int, int, int);
extern char s_404648[];

/* FUN_00333930 0x333930, 1072 bytes */
void FUN_00333930(void)
{
    short pad;
    int n;
    int y;
    int st;

    st = g_1dde818;
    switch (st) {
    case 0:
        FUN_0032fcd0();
        g_1dde808 = g_1dde800;
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && (n = g_1dde7c8) < 8) {
            switch (n) {
            case 0:
                FUN_0032ff70((int)FUN_00333d60, 1, 0, 640, 64, 352);
                g_1dde7c8++;
                break;
            case 1: case 2: case 3: case 4: case 5:
                y = (n - 1) * 32 + 144;
                FUN_0032ff70((int)FUN_00333d60, 0, n, -512, y, 300);
                g_1dde7c8++;
                break;
            case 6:
                FUN_00330010((int)FUN_00333d60, 0, 6, -512, 400, 192);
                g_1dde7c8++;
                break;
            case 7:
                FUN_0032ff70((int)FUN_00333d60, 1, 7, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            g_1dde810 = 0;
            task_create(FUN_00334170, s_404648, 0, 0, 0);
        }
        g_1dde7d0++;
        break;
    case 2:
        pad = FUN_001a3420(2, 0, 0);
        g_1dde808 = (signed char)FUN_00336520(*(signed char *)&g_1dde808, 6);
        switch (g_1dde808) {
        case 0:
            g_9cb268 = FUN_003367c0(*(signed char *)&g_9cb268, 2);
            break;
        case 1:
            g_9cb269 = FUN_003367c0(*(signed char *)&g_9cb269, 2);
            break;
        case 2:
            g_9cb26a = FUN_003367c0(*(signed char *)&g_9cb26a, 8);
            break;
        case 3:
            FUN_00336880();
            break;
        case 4:
            g_1dde7f8 = (signed char)FUN_003367c0(*(signed char *)&g_1dde7f8, 0x2f);
            if (FUN_003369a0(0x2000, 3)) {
                FUN_0014caf0(g_1dde7f8);
            }
            break;
        }
        if (pad & 1) {
            FUN_00336d00();
            g_1dde7f8 = 0;
            FUN_0014e3f0(0x126, 0);
        } else if (((pad & 0x2000) && g_1dde808 == 5) || (pad & 0x4000)) {
            if (pad & 0x2000) {
                FUN_0014e3f0(0x126, 0);
            } else {
                FUN_0014e3f0(0x13e, 0);
            }
            slots_resetGlobals();
            g_1dde818++;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            FUN_00156380((int)FUN_00331760);
            g_1dde820 = 1;
            g_1dde800 = 2;
            g_1dde7f8 = 0;
            g_1dde818 = 0;
        }
        break;
    }
}
